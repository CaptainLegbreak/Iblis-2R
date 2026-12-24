#!/usr/bin/env python3
"""Keep the verified sources consistent with each other, so the tree never needs a cleanup pass.

Every candidate is one self-contained unit, and the byte comparison alone accepts any declaration that compiles to
the same code. Left at that, units drift apart: the same callee declared with different types or names, the same
global under several names, struct members called different things at the same offset. Iblis-Codex had to clean
thousands of those up after the fact. This module checks a candidate against what the verified units already
established, before it can be submitted:

  names       a declared function or global uses the established name for its address (names.csv's, or the one
              its verified definition uses). A unit that defines the function may rename it: names change at the
              definition and callers follow.
  prototypes  a declaration of a function whose definition is verified matches the definition's prototype. Without
              a verified definition, it matches the prototype the verified callers agree on.
  globals     a declared global has the established name and type for its address.
  members     a struct member the code uses sits at the offset the verified units proved for that name, and an
              offset they proved has the name they gave it (tools/headers.py, build/members.json).
  links       a function the candidate defines does not reuse a name another verified function owns.

A declaration that must differ to match (the canonical prototype is wrong, or is missing a const) carries a reason on
the line after it: `// iblis: differs <why>`. The dispute is listed in docs/CONSISTENCY.md for the owner to settle.

  consistency.py --build     rebuild build/registry.json and docs/CONSISTENCY.md from queue/matched (owner side)
  consistency.py <file.cpp>  check one source against the registry (match.py does this for every candidate)
"""
import collections, csv, glob, json, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *

REGISTRY = os.path.join(ROOT, 'build', 'registry.json')
REPORT = os.path.join(ROOT, 'docs', 'CONSISTENCY.md')
MATCHED = os.path.join(ROOT, 'queue', 'matched')
# a runtime routine the compiler calls under another name than its object file defines: setjmp() compiles to a call of
# _setjmp or _setjmpex, and libvcruntime's setjmpex.obj names the routine __intrinsic_setjmpex
RUNTIME_SPELLINGS = {'__intrinsic_setjmpex': ('_setjmp', '_setjmpex')}
# One address, two functions: the game's operator delete[] has the same body as its operator delete, and the linker kept
# one copy of the two. The unwind code of `new T[n]` calls it as the array form (0x14151DB30, for 0x1414A9190's
# `new CommentInfo[3]`), and C++ allows no other name there. Only the name is taken: the prototype is checked as ever.
FOLDED_NAMES = {'0x00000001405462D0': ('operator delete[]',)}
DIFFERS = re.compile(r'//\s*iblis:\s*differs\b\s*(.*)')

ALIASES = {
    'size_t': 'unsigned long long', 'Size': 'unsigned long long', 'uint64_t': 'unsigned long long',
    'unsigned __int64': 'unsigned long long', '__int64': 'long long', 'int64_t': 'long long', 'intptr_t': 'long long',
    'uintptr_t': 'unsigned long long', 'ptrdiff_t': 'long long', 'uint32_t': 'unsigned int', 'int32_t': 'int',
    'uint16_t': 'unsigned short', 'int16_t': 'short', 'uint8_t': 'unsigned char', 'int8_t': 'signed char',
    'BYTE': 'unsigned char', 'WORD': 'unsigned short', 'DWORD': 'unsigned long', 'BOOL': 'int', 'unsigned': 'unsigned int',
    'signed int': 'int', 'signed': 'int', 'long int': 'long', 'unsigned long int': 'unsigned long',
    'long long int': 'long long', 'unsigned long long int': 'unsigned long long', 'short int': 'short',
    'unsigned short int': 'unsigned short',
}
TYPE_WORDS = {'unsigned', 'signed', 'int', 'char', 'short', 'long', 'float', 'double', 'bool', 'void', 'const', 'volatile',
              'struct', 'class', 'union', 'enum', '__int64', 'wchar_t'}
STRIP = re.compile(r'extern\s+"C\+*"|__declspec\s*\([^)]*\)|\b(extern|static|inline|__forceinline|virtual|noexcept|'
                   r'__cdecl|__stdcall|__fastcall|__thiscall|__vectorcall|constexpr|friend|explicit)\b')
PLACEHOLDER = re.compile(r'^(sub|g|gp|gn|gs|gsz|gb|ga|gt|gw|gpf|gf|unk)_?(0x)?[0-9A-Fa-f]{8,16}(_\w+)?$')
SLOT = re.compile(r'^(Slot|VFunc|Virtual)_?\d+$')     # what a vtable's unit calls a slot nobody has identified
IDENT_NAME = re.compile(r'^[A-Za-z_~][A-Za-z0-9_:~]*$')       # a name C++ can declare (not MSVC mangled '?..@@..')


def placeholder(name):
    tail = (name or '').split('::')[-1]
    return not name or name.startswith('sub_') or bool(PLACEHOLDER.match(tail) or SLOT.match(tail))


# ---------------------------------------------------------------- prototypes

def _split_params(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch in '(<[':
            depth += 1
        elif ch in ')>]':
            depth -= 1
        if ch == ',' and depth == 0:
            out.append(cur)
            cur = ''
        else:
            cur += ch
    if cur.strip():
        out.append(cur)
    return out


BUILTIN_RUN = {'unsigned', 'signed', 'short', 'long', 'int', 'char', '__int64'}
RUNS = {
    ('int',): 'int', ('signed',): 'int', ('signed', 'int'): 'int', ('unsigned',): 'unsigned int',
    ('unsigned', 'int'): 'unsigned int', ('short',): 'short', ('short', 'int'): 'short', ('signed', 'short'): 'short',
    ('unsigned', 'short'): 'unsigned short', ('unsigned', 'short', 'int'): 'unsigned short', ('long',): 'long',
    ('long', 'int'): 'long', ('unsigned', 'long'): 'unsigned long', ('unsigned', 'long', 'int'): 'unsigned long',
    ('long', 'long'): 'long long', ('long', 'long', 'int'): 'long long', ('signed', 'long', 'long'): 'long long',
    ('unsigned', 'long', 'long'): 'unsigned long long', ('unsigned', 'long', 'long', 'int'): 'unsigned long long',
    ('__int64',): 'long long', ('unsigned', '__int64'): 'unsigned long long', ('char',): 'char',
    ('signed', 'char'): 'signed char', ('unsigned', 'char'): 'unsigned char',
}


def _type(t, typedefs):
    """A type as a comparable string: aliases resolved, keywords and top-level const dropped, spacing fixed."""
    toks = re.findall(r'[A-Za-z_]\w*|::|[*&]|\[[^\]]*\]|[<>,()]', t)
    toks = [x for x in toks if x not in ('struct', 'class', 'union', 'enum', 'volatile')]
    for _ in range(3):                                      # typedefs and aliases, as whole tokens
        nt = []
        for x in toks:
            rep = typedefs.get(x) or (ALIASES.get(x) if x not in BUILTIN_RUN else None)
            nt += re.findall(r'[A-Za-z_]\w*|::|[*&]|\[[^\]]*\]|[<>,()]', rep) if rep else [x]
        toks = nt
    out, i = [], 0                                          # a run of builtin words is one type: 'unsigned long long'
    while i < len(toks):
        if toks[i] in BUILTIN_RUN:
            j = i
            run = []
            while j < len(toks) and (toks[j] in BUILTIN_RUN or toks[j] == 'const'):
                if toks[j] != 'const':
                    run.append(toks[j])
                j += 1
            consts = toks[i:j].count('const')
            out.append(RUNS.get(tuple(sorted(run, key=lambda w: ('unsigned', 'signed', 'short', 'long', 'int', 'char', '__int64').index(w))), ' '.join(run)))
            out += ['const'] * consts
            i = j
        else:
            out.append(toks[i])
            i += 1
    # 'const T' -> 'T const', so both spellings compare equal
    res = []
    for k, x in enumerate(out):
        if x == 'const' and k + 1 < len(out) and out[k + 1] not in ('*', '&', 'const'):
            continue
        res.append(x)
        if k > 0 and out[k - 1] == 'const' and (k < 2 or out[k - 2] in ('(', ',')) or (k == 1 and out[0] == 'const'):
            res.append('const')
    toks = res
    if '*' not in toks and '&' not in toks:
        toks = [x for x in toks if x != 'const']             # top-level const of a value is not part of the type
    while len(toks) > 1 and toks[-1] == 'const' and toks[-2] == '*':
        toks = toks[:-1]                                     # nor is a const pointer's own const
    s = ' '.join(toks)
    return re.sub(r'\s*([*&,()\[\]<>])\s*', r'\1', s).strip()


def _param(p, typedefs):
    p = p.split('=')[0].strip()
    if p in ('', 'void'):
        return None
    if p == '...':
        return '...'
    fp = re.match(r'^(.*?)\(\s*\*\s*(\w*)\s*\)\s*\((.*)\)\s*$', p)       # R (*name)(args)
    if fp:
        args = [x for x in (_param(a, typedefs) for a in _split_params(fp.group(3))) if x]
        return '%s(*)(%s)' % (_type(fp.group(1), typedefs), ','.join(args))
    toks = re.findall(r'[A-Za-z_]\w*|::|[*&]|\[[^\]]*\]|[<>,]', p)
    arr = ''
    if toks and toks[-1].startswith('['):
        arr = '*'
        toks = toks[:-1]
    if len(toks) > 1 and re.match(r'^[A-Za-z_]\w*$', toks[-1]) and toks[-1] not in TYPE_WORDS and toks[-2] != '::':
        toks = toks[:-1]                                     # the parameter's name
    return _type(' '.join(toks), typedefs) + arr


def typedefs_of(src):
    """The unit's own typedefs and using-aliases, resolved to their written types (function pointers included)."""
    out = {}
    for m in re.finditer(r'^\s*typedef\s+([^;{]+);', src, re.M):
        t = m.group(1).strip()
        fp = re.match(r'^(.*?)\(\s*(?:__\w+\s+)?\*\s*(\w+)\s*\)\s*\((.*)\)\s*$', t)
        if fp:
            out[fp.group(2)] = '%s(*)(%s)' % (fp.group(1).strip(), fp.group(3))
            continue
        m2 = re.match(r'^(.*?)\b(\w+)\s*$', t)
        if m2 and m2.group(1).strip():
            out[m2.group(2)] = m2.group(1).strip()
    for m in re.finditer(r'^\s*using\s+(\w+)\s*=\s*([^;]+);', src, re.M):
        out[m.group(1)] = m.group(2).strip()
    norm = {}
    for k, v in out.items():
        if re.match(r'^.*\(\*\)\(.*\)$', v):
            r, args = re.match(r'^(.*)\(\*\)\((.*)\)$', v).groups()
            norm[k] = '%s(*)(%s)' % (_type(r, {}), ','.join(x for x in (_param(a, {}) for a in _split_params(args)) if x))
        else:
            norm[k] = _type(v, {})
    return norm


def prototype(text, typedefs):
    """'int __fastcall FOO(D2UnitStrc* pUnit, int n = 0)' -> ('FOO', 'int(D2UnitStrc*,int)'); None if not a function."""
    text = STRIP.sub(' ', text.split('//')[0]).strip().rstrip(';{').strip()
    m = re.match(r'^(.*?)\b((?:[\w~]+::)*(?:operator\s*[^\s(]+|[\w~]+))\s*\((.*)\)\s*(const)?\s*$', text, re.S)
    if not m:
        return None
    ret, name, params = m.group(1), m.group(2), m.group(3)
    if ret.rstrip().endswith('~'):        # a destructor: the word boundary left its ~ in the return type
        ret, name = ret.rstrip()[:-1], '~' + name
    args = [x for x in (_param(p, typedefs) for p in _split_params(params)) if x]
    return name, '%s(%s)%s' % (_type(ret, typedefs), ','.join(args), ' const' if m.group(4) else '')


def global_type(text, typedefs):
    """'extern "C" D2UnitStrc* gpUnit;' -> ('gpUnit', 'D2UnitStrc*'); None if not a variable."""
    code = text.split('//')[0].strip().rstrip(';').strip()
    if '(' in code and not re.search(r'\(\s*\*', code):
        return None
    code = STRIP.sub(' ', code).strip()
    m = re.match(r'^(.*?)\b(\w+)\s*(\[[^\]]*\])?\s*$', code)
    if not m or not m.group(1).strip():
        return None
    return m.group(2), _type(m.group(1), typedefs) + ('[]' if m.group(3) else '')


def declarations(src_path):
    """Every marked declaration and definition in a unit:
    [dict(kind=def|func|data, va, name, proto, line, differs, member)]."""
    src = open(src_path, errors='replace').read()
    lines = src.splitlines()
    tds = typedefs_of(src)
    out = []
    for i, line in enumerate(lines):
        m = MARK_DEF.match(line)
        if m:
            text = ''
            for nxt in lines[i + 1:i + 8]:
                if not nxt.strip() or nxt.strip().startswith(('//', '#', 'template')):
                    continue
                text += ' ' + nxt
                if ')' in nxt or '{' in nxt:
                    break
            head = re.sub(r'\s+', ' ', text.split('{')[0]).strip()
            p = prototype(head, tds)
            if p:
                out.append(dict(kind='def', va=va_key(int(m.group(1), 16)), name=p[0], proto=p[1], line=i + 2,
                                member=False, differs=None, text=head))
            continue
        m = MARK_TRAIL.search(line)
        if not m or not line.split('//')[0].strip():
            continue
        if re.match(r'template\s*<\s*>', line):
            continue        # an instance of a published template: the library names it, and match.py checks its address
        nxt = lines[i + 1] if i + 1 < len(lines) else ''
        d = DIFFERS.search(line.split(m.group(0))[-1]) or DIFFERS.search(nxt)
        member = line.startswith((' ', '\t'))
        p = prototype(line, tds)
        if p:
            out.append(dict(kind='func', va=va_key(int(m.group(1), 16)), name=p[0], proto=p[1], line=i + 1,
                            member=member, differs=d.group(1).strip() if d else None, text=line.split('//')[0].strip()))
            continue
        g = global_type(line, tds)
        if g:
            out.append(dict(kind='data', va=va_key(int(m.group(1), 16)), name=g[0], proto=g[1], line=i + 1,
                            member=member, differs=d.group(1).strip() if d else None, text=line.split('//')[0].strip()))
    return out


# ---------------------------------------------------------------- the registry

_NAMES = {}


def names_csv():
    """names.csv by address; read once per change of the file (report() checks every verified unit with it)."""
    p = os.path.join(ROOT, 'names.csv')
    try:
        st = os.stat(p)
    except OSError:
        return {}
    key = (st.st_mtime_ns, st.st_size)
    if _NAMES.get('key') != key:
        out = {}
        for r in csv.DictReader(open(p)):
            out[va_key(r['address'])] = r
        _NAMES.update(key=key, rows=out)
    return _NAMES['rows']


PROTOBUF_DATA = {'_descriptor_': 'Descriptor', '_reflection_': 'GeneratedMessageReflection'}
WEAK_DATA = re.compile(r'(?:const |unsigned )*(?:char|void)(?: const)?\s*(?:\[\]|\*)?')


def build():
    """build/registry.json: the established name and prototype of every address the verified units use."""
    seen = collections.defaultdict(list)          # va -> [(unit, decl)]
    for d in sorted(os.listdir(MATCHED)):
        p = os.path.join(MATCHED, d, 'candidate.cpp')
        if os.path.exists(p):
            for x in declarations(p):
                seen[x['va']].append((va_key(int(d, 16)), x))
    nc = names_csv()
    funcs, data = {}, {}
    for va, uses in seen.items():
        kind = 'data' if all(x['kind'] == 'data' for _, x in uses) else 'func'
        defs = [(u, x) for u, x in uses if x['kind'] == 'def' and u == va]
        decls = [(u, x) for u, x in uses if x['kind'] != 'def' and not x['member']]
        row = nc.get(va, {})
        csv_name = row.get('name', '')
        text = None
        if defs:
            name, proto, src = defs[0][1]['name'], defs[0][1]['proto'], 'definition in ' + defs[0][0]
            text = defs[0][1]['text'] + ';'
        else:
            protos = collections.Counter(x['proto'] for _, x in decls if kind == 'data' or not x['differs'])
            if kind == 'data':                       # char[] and void* say nobody looked: a real type outranks many of them
                for t in protos:
                    protos[t] *= 0.1 if t == 'void*' else 0.05 if WEAK_DATA.fullmatch(t) else 1
                known = PROTOBUF_DATA.get(next((k for k in PROTOBUF_DATA if any(x['name'].endswith(k) for _, x in decls)), ''))
                for t in protos if known else ():
                    protos[t] *= 1000 if known in t else 1  # protoc's own variables have protoc's types
            proto = protos.most_common(1)[0][0] if protos else None
            text = next(iter(collections.Counter(x['text'] for _, x in decls if x['proto'] == proto).most_common(1)), (None,))[0]
            named = collections.Counter(x['name'] for _, x in uses if not placeholder(x['name']))
            if len(named) > 1:
                del named['default_instance_']               # every message has one: <Message>_default_instance_ says whose
            name = named.most_common(1)[0][0] if named else uses[0][1]['name']
            src = 'declarations in %d unit(s)' % len({u for u, _ in decls})
        if csv_name and not placeholder(csv_name) and not defs and (csv_name != 'default_instance_' or placeholder(name)):
            name = csv_name
        entry = dict(name=name, proto=proto, source=src, text=text)
        (data if kind == 'data' else funcs)[va] = entry
    reg = dict(note='Established names and prototypes, from the verified units (tools/consistency.py --build). '
                    'A verified definition is authoritative; otherwise the verified callers\' majority.',
               functions=funcs, data=data)
    json.dump(reg, open(REGISTRY, 'w'), indent=0, sort_keys=True)
    report(reg, seen)
    return reg


_REGISTRY = {}


def registry():
    """The registry, read again only when its file changed (a tool that judges many units asks for it each time)."""
    try:
        st = os.stat(REGISTRY)
        key = (st.st_mtime_ns, st.st_size)
        if _REGISTRY.get('key') != key:
            _REGISTRY.update(key=key, reg=json.load(open(REGISTRY)))
        return _REGISTRY['reg']
    except (OSError, ValueError):
        return dict(functions={}, data={})


def members():
    try:
        return json.load(open(os.path.join(ROOT, 'build', 'members.json')))
    except (OSError, ValueError):
        return {}


# ---------------------------------------------------------------- checking

_OWNERS = [None, None]


def _owners(reg):
    """Addresses by established name (a free function by its name, a member by Class::Name), kept for the same
    registry object: report() checks every verified unit against one registry."""
    if _OWNERS[0] is not reg:
        owners = collections.defaultdict(set)
        for table in ('functions', 'data'):
            for va, e in reg.get(table, {}).items():
                owners[e['name']].add(va)
        _OWNERS[:] = [reg, owners]
    return _OWNERS[1]


_UNIFY = None


def unified(proto):
    """A prototype with every struct name replaced by its type cluster's name (build/type_unify.json,
    tools/typeunify.py), so names proved to be one type compare equal."""
    global _UNIFY
    if _UNIFY is None:
        _UNIFY = {}
        try:
            for c in json.load(open(os.path.join(ROOT, 'build', 'type_unify.json')))['clusters']:
                for n in c['names']:
                    _UNIFY[n] = c['name']
        except (OSError, ValueError, KeyError):
            pass
    if not proto:
        return proto
    # a qualified name compares as written in the source, without the global '::' or the spaces _type puts around it
    proto = re.sub(r'(^|[(,<])\s*::\s*', r'\1', re.sub(r'\s*::\s*', '::', proto))
    proto = re.sub(r'[A-Za-z_][\w:]*', lambda m: LIBRARY_TYPES.get(m.group(0), m.group(0)), proto)
    if not _UNIFY:
        return proto
    return re.sub(r'[A-Za-z_]\w*', lambda m: _UNIFY.get(m.group(0), m.group(0)), proto)


# Names verified units gave a library's own class before its header was in Source/Include: the same type as the
# class the header declares (each proved by its members or its code, as noted).
LIBRARY_TYPES = {'string': 'String_1400357E0', 'google::protobuf::string': 'String_1400357E0',   # its typedef, stubs/common.h
    # protobuf 2.6.1's io::CodedInputStream (Source/Include/google/protobuf/io/coded_stream.h): its members at the
    # offsets coded_stream.h gives them (0x141367F80 and its clones), ReadLittleEndian32's fallback (0x1406E4260)
    'CodedInput_1411A7D50': 'google::protobuf::io::CodedInputStream',
    'Stream_1406E4260': 'google::protobuf::io::CodedInputStream',
    # protobuf's integer typedefs (stubs/common.h, for MSVC)
    'google::protobuf::uint8': 'unsigned char', 'google::protobuf::int8': 'signed char',
    'google::protobuf::uint16': 'unsigned short', 'google::protobuf::int16': 'short',
    'google::protobuf::uint32': 'unsigned int', 'google::protobuf::int32': 'int',
    'google::protobuf::uint64': 'unsigned long long', 'google::protobuf::int64': 'long long',
    # the same, as a unit that says `using` names them (0x1406A2250)
    'CodedInputStream': 'google::protobuf::io::CodedInputStream', 'io::CodedInputStream':
    'google::protobuf::io::CodedInputStream', 'uint8': 'unsigned char', 'uint32': 'unsigned int',
    'uint64': 'unsigned long long', 'int32': 'int', 'int64': 'long long',
    # protobuf's RepeatedField (repeated_field.h), as 0x14110B050 writes it
    'RepeatedField': 'google::protobuf::RepeatedField',
}


_BLIZZARD = None


def blizzard_names():
    """address -> the names Blizzard's own generated sources give it (build/proto_names.json: messages, functions and the
    files' own variables). They outrank what verified units guessed: a declaration by one of them is right as it is."""
    global _BLIZZARD
    if _BLIZZARD is None:
        _BLIZZARD = collections.defaultdict(set)
        try:
            d = json.load(open(os.path.join(ROOT, 'build', 'proto_names.json')))
        except (OSError, ValueError):
            return _BLIZZARD
        for va, e in d.get('functions', {}).items():
            if e.get('name'):
                _BLIZZARD[va_key(va)].add(e['name'].split('::')[-1])
        for m in d.get('messages', {}).values():
            if m.get('default_instance'):
                _BLIZZARD[va_key(m['default_instance'])] |= {'default_instance_', m['cls'].split('::')[-1] + '_default_instance_'}
        for names in d.get('file_symbols', {}).values():
            for n, va in names.items():
                _BLIZZARD[va_key(va)].add(n)
        # the linker folded equal accessors of several classes: each header's name for the one copy is right
        for f in glob.glob(os.path.join(ROOT, 'Source', 'Proto', '**', '*.pb.h'), recursive=True):
            for n, va in re.findall(r'\b(mutable_\w+)\(\)[^\n]*;\s*// (0x[0-9A-F]{16})', open(f, encoding='utf-8').read()):
                _BLIZZARD[va].add(n)
    return _BLIZZARD


def check(src_path, target_va=None, reg=None, probed=None):
    """Problems (strings) that keep a candidate from joining the verified tree. probed: headers.probe() output."""
    reg = reg or registry()
    nc = names_csv()
    problems = []
    rel = os.path.basename(src_path)
    defined_here = {x['va'] for x in declarations(src_path) if x['kind'] == 'def'}
    owners = _owners(reg)
    for x in declarations(src_path):
        va, name = x['va'], x['name']
        table = reg['data'] if x['kind'] == 'data' else reg['functions']
        e = table.get(va)
        csv_name = nc.get(va, {}).get('name', '')
        where = '%s:%d' % (rel, x['line'])
        if x['kind'] == 'def':
            # a definition may (re)name and (re)type its function; it must not take a name another address owns
            other = owners.get(name, set()) - {va}
            if other and not placeholder(name):
                problems.append('%s: %s is already the name of %s; a second definition by that name would not link'
                                % (where, name, ', '.join(sorted(other))))
            continue
        if va in defined_here or name.split('::')[-1] in blizzard_names().get(va, ()):
            continue
        want = e['name'] if e else (csv_name if csv_name and not placeholder(csv_name) and IDENT_NAME.match(csv_name) else None)
        local_ctor = x['member'] and x['proto'].startswith('(')      # a constructor is named by its own class
        # a name that only other declarations gave (no verified definition) can be disputed like a prototype
        disputed = bool(x['differs']) and bool(e) and str(e.get('source', '')).startswith('declarations')
        if name in RUNTIME_SPELLINGS.get(want, ()):
            continue
        if want and name not in FOLDED_NAMES.get(va, ()) and not placeholder(want) and not local_ctor and not disputed \
                and name.split('::')[-1] != want.split('::')[-1] \
                and '~' not in (x.get('text') or '').split('(')[0] and not want.split('::')[-1].startswith('~'):
            # a destructor is named by its class, whatever another unit called its address
            problems.append('%s: %s is %s in the verified tree; declare it under that name' % (where, va, want))
        if x['member'] or not e or not e.get('proto') or x['differs']:
            continue
        if x['proto'] != e['proto'] and unified(x['proto']) != unified(e['proto']):
            problems.append('%s: %s %s is declared %s here but %s by its %s; use that prototype, or say why it must differ '
                            'with `// iblis: differs <reason>` on the next line' % (
                                where, 'global' if x['kind'] == 'data' else 'function', want or name, x['proto'],
                                e['proto'], e['source']))
    if probed:
        known = members()
        for n, f, off, size, decl in probed:
            mem = known.get(n, {})
            if f in mem and mem[f][0] != off:
                problems.append('%s::%s sits at 0x%X here but at 0x%X in the verified tree (%s): fix the layout'
                                % (n, f, off, mem[f][0], mem[f][3]))
                continue
            same = [g for g, v in mem.items() if v[0] == off and g != f and v[1] == size and not g.startswith(('_unk', 'unk', 'pad'))]
            arms = [g for g, v in mem.items() if v[0] == off]
            if len(same) == 1 and len(arms) == 1 and f not in mem and not f.startswith(('_unk', 'unk', 'pad')):
                problems.append('%s+0x%X is %s in the verified tree (%s), not %s: use that name'
                                % (n, off, same[0], mem[same[0]][3], f))
    return problems


# ---------------------------------------------------------------- the report

def report(reg, seen):
    """docs/CONSISTENCY.md: what the verified units disagree about, for the owner to settle by rework."""
    rows = collections.defaultdict(list)
    priv = 0
    for d in sorted(os.listdir(MATCHED)):
        p = os.path.join(MATCHED, d, 'candidate.cpp')
        if not os.path.exists(p):
            continue
        if re.search(r'^\s*struct\s+\w+\s*\{', open(p, errors='replace').read(), re.M):
            priv += 1
        for prob in check(p, reg=reg):
            kind = 'names' if 'under that name' in prob else 'links' if 'would not link' in prob else 'prototypes'
            rows[kind].append('0x%s %s' % (d, prob))
    disputes = ['0x%s:%d %s: %s' % (u[2:], x['line'], x['name'], x['differs'])
                for va, uses in seen.items() for u, x in uses if x['differs']]
    out = ['# Consistency of the verified tree', '',
           'Generated by `tools/consistency.py --build` from queue/matched; do not edit. New candidates are checked '
           'against build/registry.json by match.py, so these numbers only fall: each line is fixed by a rework '
           '(`claim.py --rework <VA>`).', '',
           '| | units |', '|---|---|',
           '| verified units | %d |' % len([d for d in os.listdir(MATCHED) if os.path.exists(os.path.join(MATCHED, d, 'candidate.cpp'))]),
           '| units that still define private structs | %d |' % priv,
           '| declarations under a different name | %d |' % len(rows['names']),
           '| declarations with a different prototype | %d |' % len(rows['prototypes']),
           '| definitions reusing another address\'s name | %d |' % len(rows['links']),
           '| recorded disputes (`iblis: differs`) | %d |' % len(disputes), '']
    for kind, title in (('names', 'Different names'), ('prototypes', 'Different prototypes'), ('links', 'Name clashes'),
                        ('disputes', 'Disputes')):
        items = disputes if kind == 'disputes' else rows[kind]
        if items:
            out += ['## ' + title, ''] + ['- ' + r for r in sorted(items)] + ['']
    open(REPORT, 'w').write('\n'.join(out))
    print('%s: %d names, %d prototypes, %d clashes, %d disputes' % (
        os.path.relpath(REPORT, ROOT), len(rows['names']), len(rows['prototypes']), len(rows['links']), len(disputes)))


if __name__ == '__main__':
    if sys.argv[1:] == ['--build']:
        r = build()
        print('build/registry.json: %d functions, %d globals' % (len(r['functions']), len(r['data'])))
    elif len(sys.argv) == 2:
        probs = check(sys.argv[1])
        print('\n'.join(probs) or 'consistent')
        sys.exit(1 if probs else 0)
    else:
        die(__doc__)
