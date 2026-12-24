#!/usr/bin/env python3
"""Candidates cut from Blizzard's own generated protobuf sources (Source/Proto/*.pb.cc; Source/Proto/README.md).

  protogen.py <VA>            write work/<VA>/protogen.cpp: the function as protoc wrote it, under its real name, in the
                              variant match.py calls EQUAL (link-time inlining differs from one function to the next)
  protogen.py --all [--jobs N] [--kind New]      every function build/proto_names.json names; prints a summary
  protogen.py --all --commit  replace the verified sources that a generated one matches as well (recorded in
                              result.json "reworks", like tools/modernize.py); open functions are left in work/ to submit

A serializer, ByteSize or parser is drafted from what the original calls (tailored()): a field writer or message helper it calls
was kept out of line, one it does not call was inlined, down to a sub-message's own function.

It writes drafts and nothing else: match.py judges each one. A function no variant matches keeps its source."""
import argparse, collections, glob, itertools, json, os, re, shutil, sys, time
from multiprocessing import Pool
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *

NAMES = json.load(open(os.path.join(ROOT, 'build', 'proto_names.json')))
PROTO = os.path.join(ROOT, 'Source', 'Proto')
NOINLINE, FORCE = '__declspec(noinline)', '__forceinline'
REP_DTOR, REP_CLEAR = 'IBLIS_REPEATED_DTOR ' + NOINLINE, 'IBLIS_REPEATED_CLEAR ' + NOINLINE
MSG = lambda how: ['IBLIS_MSG_SIZE ' + how, 'IBLIS_MSG_TOARRAY ' + how, 'IBLIS_MSG_READ ' + how]

# What link-time code generation did around a function: the switches of google/protobuf/generated_ltcg.h, whether the
# message helpers retail kept out of line are declared as such (x.ltcg.h), and whether the default instance and the
# empty string are file-local (no other file writes them, which only the whole program shows). The plainest first.
VARIANTS = {
    'New':       [([], 0, 0), ([], 0, 1), (['IBLIS_SHCTOR ' + FORCE], 0, 1), (['IBLIS_CTOR ' + NOINLINE], 0, 0), (['IBLIS_SHCTOR ' + NOINLINE], 0, 0),
                  (['IBLIS_CTOR ' + NOINLINE, 'IBLIS_SHCTOR ' + NOINLINE], 0, 0)],
    '~':         [([], 0, 0), ([], 0, 1), (['IBLIS_SHDTOR ' + FORCE], 0, 1), (['IBLIS_DTOR ' + NOINLINE], 0, 0), (['IBLIS_SHDTOR ' + NOINLINE], 0, 0),
                  ([REP_DTOR], 0, 0), ([REP_DTOR], 0, 1), ([REP_DTOR, 'IBLIS_SHDTOR ' + FORCE], 0, 1), ([REP_DTOR, 'IBLIS_SHDTOR ' + NOINLINE], 0, 0)],
    'destructor': [(['IBLIS_DTOR ' + NOINLINE] + d, 0, l) for d in ([], ['IBLIS_SHDTOR ' + FORCE], [REP_DTOR], [REP_DTOR, 'IBLIS_SHDTOR ' + FORCE],
                                                                    ['IBLIS_SHDTOR ' + NOINLINE]) for l in (0, 1)],
    'SharedDtor': [([], 0, 0), ([], 0, 1), ([REP_DTOR], 0, 0), ([REP_DTOR], 0, 1)],
    'SharedCtor': [([], 0, 0), ([], 0, 1), (['IBLIS_KEPT_EMPTY_STRING'], 0, 0), (['IBLIS_KEPT_EMPTY_STRING'], 0, 1)],
    'Clear':     [([], 0, 0), ([], 0, 1), ([REP_CLEAR], 0, 0), ([REP_CLEAR], 0, 1)],
    'IsInitialized': [([], 0, 0)],
    'MergeFrom': [([], 0, 0)],
    'GetMetadata': [([], 0, 0)],
    'SerializeWithCachedSizes': [([], 0, 0)],
    'ByteSize':  [([], 0, 0), (MSG(FORCE), 1, 0), (MSG(FORCE), 1, 1), ([], 0, 1), (['IBLIS_READ'], 0, 0), (MSG(FORCE), 0, 0)],
    'SerializeWithCachedSizesToArray': [([], 0, 0), (MSG(FORCE), 1, 0), (['IBLIS_PLAIN'], 0, 0), (MSG(FORCE), 1, 1), (MSG(FORCE), 0, 0)],
    'MergePartialFromCodedStream': [(['IBLIS_PLAIN'], 1, 0), ([], 1, 0), (['IBLIS_READ'], 1, 0), (['IBLIS_PLAIN'], 0, 0), (MSG(FORCE), 1, 0), (MSG(FORCE), 1, 1), ([], 1, 1), (['IBLIS_PLAIN'] + MSG(FORCE), 0, 0)],
}

NEW = VARIANTS['New']      # New compiles its class's destructor too (the vtable holds it): work() adds the destructor's variant


def function_text(cc, cls, name):
    """(1-based line, text) of cls::name's definition in a generated file."""
    pat = r'^(?:[^\s/#}][^\n(]*[ *])?%s::%s\(' % (cls, re.escape(name))
    for m in re.finditer(pat, cc, re.M):
        head = cc[m.start():cc.index('{', m.start())]
        if name in ('MergeFrom', 'CopyFrom') and '::google::protobuf::Message&' not in head:
            continue
        if name == cls and 'from' in head:
            continue
        end = cc.index('\n}\n', m.start()) if cc[m.start():].split('\n', 1)[0].count('}') == 0 else cc.index('\n', m.start()) - 1
        return cc.count('\n', 0, m.start()) + 1, cc[m.start():end + 2].rstrip('\n')
    return None, None


def qualify(text, ns, cls, name):
    """The definition written outside its namespaces: ns::cls::name, and the class's own type in what it returns."""
    first, rest = text.split('(', 1)
    ret = first[:first.rindex(cls + '::' + name)]
    ret = re.sub(r'(?<![\w:])%s\b' % cls, ns + '::' + cls, ret)
    return '%s%s::%s::%s(%s' % (ret, ns, cls, name, rest)


def local_default(text, cls):
    return re.sub(r'(?<![\w>.:])default_instance_\b', cls + '_default_instance_', text)


def original_path(file):
    """The path Blizzard compiled a generated file under (its GOOGLE_CHECKs hold it)."""
    return PATHS.get(file)


PATHS = {}


BY_CLASS = {m['cls']: m for m in NAMES['messages'].values()}


def callees(va):
    """The sub-messages whose Clear a message's Clear calls, in order."""
    m = NAMES['messages'][NAMES['functions'][va_key(va)]['message']]
    cc = open(os.path.join(PROTO, m['file'][:-6] + '.pb.cc'), encoding='utf-8').read()
    text = function_text(cc, m['cls'].split('::')[-1], 'Clear')[1] or ''
    return list(dict.fromkeys(re.findall(r'->::([\w:]+)::Clear\(\)', text)))


WRITERS = {0x1406A9F70: 'UInt32', 0x1406A22E0: 'UInt64', 0x1406ACF80: 'Bool', 0x1406A3F40: 'String', 0x1409F2A10: 'Fixed32', 0x1409F2A80: 'Fixed64', 0x140A19F20: 'Double'}


def calls(va):
    """The functions the original calls (or jumps to), in order."""
    import capstone
    cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    a, n = int(va_key(va), 16), functions()[va_key(va)]['size']
    out = [int(i.op_str, 16) for i in cs.disasm(IMG.read(a - BASE, n), a) if i.mnemonic in ('call', 'jmp') and i.op_str.startswith('0x')]
    return [t for t in out if not a <= t < a + n]


HELPER = {'SerializeWithCachedSizesToArray': 'WriteMessageNoVirtualToArray', 'ByteSize': 'MessageSizeNoVirtual',
          'MergePartialFromCodedStream': 'ReadMessageNoVirtual'}
ALIAS = {'UInt32': 'UInt32', 'UInt64': 'UInt64', 'Int64': 'UInt64', 'Bool': 'Bool', 'String': 'String', 'Bytes': 'String', 'Fixed32': 'Fixed32',
         'SFixed32': 'Fixed32', 'Fixed64': 'Fixed64', 'SFixed64': 'Fixed64', 'Double': 'Double'}
LIBRARY = {0x1409F2F90, 0x1409F1CA0, 0x1409F1DD0, 0x1409F32A0, 0x1409F1FB0}
KEPT_HELPERS = {}


def folded():
    """Adds the members a .pb.h gives an address build/proto_names.json has no name for: the linker folded several classes' copies there.
    Every name is one; the first is tried first."""
    key = {m['cls']: k for k, m in NAMES['messages'].items()}
    for c in BY_CLASS:
        if not os.path.exists(header(c)):
            continue
        s, cls = open(header(c), encoding='utf-8').read(), c.split('::')[-1]
        a = s.find('\nclass %s : public ' % cls)
        for n, va in re.findall(r'\n  [^\n]*?(~?\w+)\([^\n]*// (0x[0-9A-F]{16})(?=\n)', s[a:s.find('\n};', a)]) if a >= 0 else ():
            if n == cls or n.startswith(('mutable_', 'MergeFrom', 'CopyFrom')):
                continue
            e = dict(name=c + '::' + n, message=key[c])
            old = NAMES['functions'].get(va)
            if old is None:
                NAMES['functions'][va] = dict(e, also=[])
            elif 'also' in old:
                old['also'].append(e)


def kept_helpers(fn):
    """The out-of-line copies of a message helper: message class -> (address, its declaration)."""
    if fn not in KEPT_HELPERS:
        out = KEPT_HELPERS[fn] = {}
        for d, _, fs in os.walk(PROTO):
            for f in fs:
                if f.endswith('.ltcg.h'):
                    for m in re.finditer(r'^(template <>)\n([^\n]*WireFormatLite::%s< ::([\w:]+)>[^\n]*//\s*(0x[0-9A-F]{16}))' % fn,
                                         open(os.path.join(d, f), encoding='utf-8').read(), re.M):
                        out[m.group(3)] = (int(m.group(4), 16), m.group(1) + '\n' + m.group(2))
        for f in glob.glob(os.path.join(Q, 'matched', '*', 'candidate.cpp')) + [os.path.join(WORK, '_protogen', short(v), 'candidate.cpp') for v in EQUAL]:
            text = open(f, encoding='utf-8', errors='replace').read() if os.path.exists(f) else ''
            for m in re.finditer(r'^(template <>)\n([^\n]*WireFormatLite::%s< ::([\w:]+)>[^\n]*//\s*(0x[0-9A-F]{16}))' % fn, text, re.M) if 'template <>' in text else ():
                out.setdefault(m.group(3), (int(m.group(4), 16), m.group(1) + '\n' + m.group(2)))
    return KEPT_HELPERS[fn]


EQUAL = []


def tailored(va):
    """What the original's calls say about the sub-messages: a list of (declarations of the helpers it calls, the sub-messages
    whose own function was inlined here, innermost first). Calls nobody has a name for are helpers of the sub-messages left over,
    in order: more than one way to pair them gives more than one answer."""
    e = NAMES['functions'][va_key(va)]
    kind = e['name'].split('::')[-1]
    fn, called = HELPER[kind], calls(va)
    known = kept_helpers(fn)
    own = {f['name'].rsplit('::', 1)[0]: int(a, 16) for a, f in NAMES['functions'].items() if f.get('name', '').endswith('::' + kind)}
    explained = {a for a, _ in known.values()} | set(own.values()) | set(WRITERS) | LIBRARY
    new = [a for a in dict.fromkeys(called) if a not in explained]
    new = [a for a in new if functions().get(va_key(a), {}).get('state') != 'middleware']
    if fn == 'ReadMessageNoVirtual':
        new = [a for a in new if role(a) == ('read',)]

    def subs(c):
        m = BY_CLASS[c]
        cc = open(os.path.join(PROTO, m['file'][:-6] + '.pb.cc'), encoding='utf-8').read()
        text = function_text(cc, c.split('::')[-1], kind)[1] or ''
        used = re.findall(fn + r'\(\s*(?:\d+,\s*)?this->(\w+)\(|' + fn + r'\(\s*(?:\d+,\s*)?input,\s*(?:mutable_|add_)(\w+)\(', text)
        by = {}
        for t, f in fields_of(m):
            by.setdefault(f, t)
        return [t for t in dict.fromkeys(by.get(x or y) for x, y in used) if t in BY_CLASS]

    def sort(cs):
        """(kept, open question, inlined)"""
        kept = [t for t in cs if t in known and known[t][0] in called]
        direct = [t for t in cs if t not in kept and own.get(t) in called]
        rest = [t for t in cs if t not in kept and t not in direct]
        return kept, [t for t in rest if t not in known], [t for t in rest if t in known]

    kept, left, inlined = sort(subs(e['name'].rsplit('::', 1)[0]))
    out = []
    for pick in itertools.islice(itertools.combinations(left, min(len(new), len(left))), 6):
        decls = {t: known[t][1] for t in kept}
        for t, a in zip(pick, new):
            d = next(iter(known.values()))[1]
            old = re.search(r'< ::([\w:]+)>', d).group(1)
            decls[t] = re.sub(r'0x[0-9A-F]{16}', '0x%016X' % a, d.replace('::' + old, '::' + t))
        done, todo = [], [t for t in left if t not in pick] + inlined
        for _ in range(3):
            more = []
            for t in todo:
                if t not in done:
                    done.insert(0, t)
                    k, q, i = sort(subs(t))
                    decls.update({x: known[x][1] for x in k})
                    more += [x for x in q + i if x not in decls]
            todo = more
        out.append((list(decls.values()), done))
    return out


def enum_checks(va):
    """The X_IsValid functions a parser uses, as forced inline: their text is in the .pb.cc of the enum's file."""
    c = NAMES['functions'][va_key(va)]['name'].rsplit('::', 1)[0]
    text = function_text(open(header(c)[:-1] + 'cc', encoding='utf-8').read(), c.split('::')[-1], 'MergePartialFromCodedStream')[1] or ''
    out = []
    for q in dict.fromkeys(re.findall(r'::([\w:]+_IsValid)\(value\)', text)):
        ns, n = q.rsplit('::', 1)
        if n not in ENUMS:
            for d, _, fs in os.walk(PROTO):
                for f in fs:
                    if f.endswith('.pb.cc'):
                        t = open(os.path.join(d, f), encoding='utf-8').read()
                        for m in re.finditer(r'^bool (\w+_IsValid)\(int value\) \{\n.*?^\}\n', t, re.M | re.S):
                            ENUMS.setdefault(m.group(1), []).append((re.findall(r'^namespace (\w+) \{', t, re.M), m.group(0)))
        for space, body in ENUMS.get(n, ()):
            if '::'.join(space) == ns:
                out += ['namespace %s {' % x for x in space] + ['__forceinline ' + body.rstrip()] + ['}'] * len(space) + ['']
                break
    return out


ENUMS = {}
ADDS = {}


def known_adds():
    """RepeatedPtrField<T>::Add's copies: element type -> address, from the sources that match."""
    if not ADDS:
        ADDS['google::protobuf::string'] = 0x140620C60
        for f in glob.glob(os.path.join(Q, 'matched', '*', 'candidate.cpp')) + [os.path.join(WORK, '_protogen', short(v), 'candidate.cpp') for v in EQUAL]:
            text = open(f, encoding='utf-8', errors='replace').read() if os.path.exists(f) else ''
            for m in re.finditer(r'RepeatedPtrField< ::([\w:]+)>::Add\(\);\s*// (0x[0-9A-F]{16})', text):
                ADDS.setdefault(m.group(1), int(m.group(2), 16))
    return ADDS


def accessors(va, subs=()):
    """What a parser's calls say of the accessors it uses: [(switches, declarations of the RepeatedPtrField<T>::Add it calls)]"""
    c0, called = NAMES['functions'][va_key(va)]['name'].rsplit('::', 1)[0], calls(va)
    defs, repeated = [], []
    for c in (c0,) + tuple(subs):
        cls, m = c.split('::')[-1], BY_CLASS[c]
        hd = open(header(c), encoding='utf-8').read()
        for f, a in re.findall(r'^#ifndef IBLIS_KEPT_%s_(\w+)   // [^\n]*(0x[0-9A-F]{16})' % cls, hd, re.M):
            if int(a, 16) in called:
                defs.append('IBLIS_KEPT_%s_%s' % (cls, f))
        for f, a in re.findall(r'^#if [^\n]*IBLIS_INLINED_%s_(\w+)\)   // [^\n]*(0x[0-9A-F]{16})' % cls, hd, re.M):
            if int(a, 16) not in called:
                defs.append('IBLIS_INLINED_%s_%s' % (cls, f))
        text = function_text(open(header(c)[:-1] + 'cc', encoding='utf-8').read(), cls,
                             'MergePartialFromCodedStream')[1] or ''
        types = dict((f, t) for t, f in re.findall(r'^inline ::([\w:]+)\* %s::add_(\w+)\(\)' % cls, hd, re.M))
        repeated += [types[f] for f in re.findall(r'\badd_(\w+)\(\)', text) if f in types]
    repeated = list(dict.fromkeys(repeated))
    known = known_adds()
    kept = [(t, known[t]) for t in repeated if known.get(t) in called]
    left = [t for t in repeated if t not in known]
    new = [a for a in dict.fromkeys(called) if role(a) == ('add',) and a not in known.values()]
    out = []
    for pick in itertools.islice(itertools.combinations(left, min(len(new), len(left))), 4):
        out.append((defs, ['template <> ::%s* RepeatedPtrField< ::%s>::Add();   // 0x%016X' % (t, t, a) for t, a in kept + list(zip(pick, new))]))
    return out


def declare_adds(adds):
    out = ['#include "google/protobuf/repeated_field.h"', '// kept out of line by link-time code generation']
    for t in (re.search(r'< ::([\w:]+)>', a).group(1) for a in adds):
        if t != 'google::protobuf::string':
            ns, cls = t.rsplit('::', 1)
            out.append(' '.join('namespace %s {' % n for n in ns.split('::')) + ' class %s; ' % cls + '}' * len(ns.split('::')))
    return out + ['namespace google {', 'namespace protobuf {'] + list(adds) + ['}  // namespace protobuf', '}  // namespace google', '']


ROLES = {}


def role(t):
    """What an unnamed callee of a parser is, from its first instructions and calls: ('mutable', has-bit number), ('add',) for
    RepeatedPtrField<T>::Add, ('read',) for ReadMessageNoVirtual<T>, or None."""
    import capstone
    if t not in ROLES:
        ROLES[t] = None
        f = functions().get(va_key(t))
        if f and f['state'] not in ('middleware', 'missing', 'protected', 'stub') and f['size'] > 40:
            head = list(itertools.islice(capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64).disasm(IMG.read(t - BASE, 64), t), 8))
            for i in head:
                m = re.fullmatch(r'dword ptr \[rcx \+ (0x1[0-9a-f])\], (\w+)', i.op_str)
                if i.mnemonic == 'or' and m and bin(int(m.group(2), 0)).count('1') == 1:
                    ROLES[t] = ('mutable', (int(m.group(1), 16) - 0x10) * 8 + int(m.group(2), 0).bit_length() - 1)
                    break
            else:
                c = calls(t)
                if 0x1409F1180 in c and len(c) >= 2:
                    ROLES[t] = ('read',)
                elif 0x1409EF5D0 in c:
                    ROLES[t] = ('add',)
    return ROLES[t]


def header(c):
    return os.path.join(PROTO, BY_CLASS[c]['file'][:-6] + '.pb.h')


def has_bits(c):
    """has-bit number -> field name"""
    s = open(header(c), encoding='utf-8').read()
    return {int(w) * 32 + int(b, 16).bit_length() - 1: f for f, w, b in
            re.findall(r'^inline void %s::set_has_(\w+)\(\) \{\n  _has_bits_\[(\d+)\] \|= (0x[0-9a-f]+)u;' % c.split('::')[-1], s, re.M)}


FIELDS = {}


def fields_of(m):
    """(message class, field name) of a message's sub-message fields, from its .pb.h."""
    if m['cls'] not in FIELDS:
        hd = open(os.path.join(PROTO, m['file'][:-6] + '.pb.h'), encoding='utf-8').read()
        c = m['cls'].split('::')[-1]
        FIELDS[m['cls']] = list(dict.fromkeys(re.findall(r'^inline (?:const )?::([\w:]+)[&*] %s::(?:mutable_|add_)?(\w+)\(' % c, hd, re.M)))
        FIELDS[m['cls']] = [x for x in FIELDS[m['cls']] if not x[1].startswith('release_')]
    return FIELDS[m['cls']]


def read_once(text, c, again=()):
    """A ByteSize or serializer that reads default_instance_ once for the sub-messages of a field group (or of the function,
    where there are no groups), as link-time code generation did: it knew that no function called here changes it. After a call it
    knew nothing of, the original reads it again: `again` names those sub-messages."""
    cls = c.split('::')[-1]
    subs = {f for t, f in fields_of(BY_CLASS[c]) if t in BY_CLASS}
    fresh = {f for t, f in fields_of(BY_CLASS[c]) if t in again}
    use = re.compile(r'this->(\w+)\(\)')
    lines, out = text.split('\n'), []
    group = [i for i, l in enumerate(lines) if re.match(r'^  if \(_has_bits_\[.*0xffu', l)] or [0]
    for a, b in zip(group, group[1:] + [len(lines)]):
        at = [i for i in range(a, b) if any(m.group(1) in subs for m in use.finditer(lines[i]))]
        if len(at) < 2:
            continue
        i = at[0]
        while not re.match(r'^ *if \(has_', lines[i]):
            i -= 1
        while lines[i - 1].strip().startswith('//'):
            i -= 1
        pad = re.match(r' *', lines[i]).group(0)
        for j in at:
            if j != at[-1] and any(m.group(1) in fresh for m in use.finditer(lines[j])):
                k = next(k for k in range(j, b) if lines[k] == pad + '}')
                lines[k] = pad + '  default_instance = default_instance_;\n' + lines[k]
            lines[j] = use.sub(lambda m: '(%s_ != NULL ? *%s_ : *default_instance->%s_)' % ((m.group(1),) * 3) if m.group(1) in subs else m.group(0), lines[j])
        lines[i] = '%s// read once here, as the image does (LTCG); protoc has this->x() below\n%sconst %s* default_instance = default_instance_;\n%s' % (
            pad, pad, cls, lines[i])
    return '\n'.join(lines)


REPEATED_CLEAR = 0x1406B48B0       # RepeatedPtrField<T>::Clear of every message type: the linker folded them


def repeated_messages(va, subs):
    """The element types of the lists of messages a Clear empties, in order, those of the sub-messages inlined into it first."""
    out = []
    for c in tuple(subs) + (NAMES['functions'][va_key(va)]['name'].rsplit('::', 1)[0],):
        cls, hd = c.split('::')[-1], open(header(c), encoding='utf-8').read()
        types = dict((f, t) for t, f in re.findall(r'^inline ::([\w:]+)\* %s::add_(\w+)\(\)' % cls, hd, re.M))
        text = function_text(open(header(c)[:-1] + 'cc', encoding='utf-8').read(), cls, 'Clear')[1] or ''
        out += [types[f] for f in re.findall(r'^ *(\w+)_\.Clear\(\);', text, re.M) if types.get(f) in BY_CLASS]
    return out


def cleared(va):
    """The sub-messages whose Clear was inlined into a message's Clear, innermost first: those whose own the original does not call."""
    called = set(calls(va))
    own = {f['name'].rsplit('::', 1)[0]: int(a, 16) for a, f in NAMES['functions'].items() if f.get('name', '').endswith('::Clear')}
    out = []

    def visit(c, deep):
        cc = open(header(c)[:-1] + 'cc', encoding='utf-8').read()
        text = function_text(cc, c.split('::')[-1], 'Clear')[1] or ''
        for t in dict.fromkeys(re.findall(r'->::([\w:]+)::Clear\(\)', text)):
            if t in BY_CLASS and own.get(t) not in called and t not in out and os.path.exists(header(t)):
                if deep < 4:
                    visit(t, deep + 1)
                out.append(t)
    visit(NAMES['functions'][va_key(va)]['name'].rsplit('::', 1)[0], 0)
    return tuple(out)


def draft(va, variant, inline=(), decls=None, once=False, direct=False, adds=(), checks=()):
    va = va_key(va)
    e = NAMES['functions'][va]
    msg = NAMES['messages'][e['message']]
    q = msg['cls']
    ns, cls = q.rsplit('::', 1)
    base = msg['file'][:-6]
    dtor = e.get('kind') == 'deleting destructor'
    name = '~' if dtor else e['name'].split('::')[-1]
    defs, spec, local = variant
    cc = open(os.path.join(PROTO, base + '.pb.cc'), encoding='utf-8').read()
    hd = open(os.path.join(PROTO, base + '.pb.h'), encoding='utf-8').read()
    out = ['// %s, as protoc wrote it in %s.pb.cc' % (q + '::' + (name if not dtor else '~' + cls), base.split('/')[-1]),
           '// (Source/Proto/README.md; drafted by tools/protogen.py).']
    if defs or local:
        out.append('// The switches below are what link-time code generation did here, not part of the source.')
    out += ['#define ' + d for d in defs] + (['#define IBLIS_LOCAL'] if local else [])
    if adds:
        out += declare_adds(adds)
    out += ['#include "%s.pb.h"' % base]
    if name in ('MergeFrom', 'GetMetadata'):
        out += ['#include "google/protobuf/generated_message_reflection.h"', '#include "google/protobuf/reflection_ops.h"']
    out += ['#include "google/protobuf/generated_ltcg.h"']
    if decls:
        out += ['', 'namespace google {', 'namespace protobuf {', 'namespace internal {', ''] + list(decls) + \
               ['', '}  // namespace internal', '}  // namespace protobuf', '}  // namespace google']
    elif spec:
        out.append('#include "%s.ltcg.h"' % base)
    out.append('')
    if checks:
        out += ['// the enum checks, inlined here by link-time code generation'] + list(checks)
    if local and name in ('New', '~'):
        out += ['namespace %s {' % n for n in ns.split('::')]
        out += ['// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew',
                'static %s* %s_default_instance_;   // %s' % (cls, cls, va_key(msg['default_instance']))] + ['}  // namespace ' + n for n in reversed(ns.split('::'))] + ['']
    if name == 'GetMetadata':
        sym = symbols(base)
        out += ['namespace %s {' % n for n in ns.split('::')]
        for v, t in (('descriptor_', 'const ::google::protobuf::Descriptor*'),
                     ('reflection_', 'const ::google::protobuf::internal::GeneratedMessageReflection*')):
            out.append('extern %s %s_%s;   // %s' % (t, cls, v, sym[cls + '_' + v]))
        out += ['void protobuf_AssignDescriptorsOnce();   // ' + sym['protobuf_AssignDescriptorsOnce']] + ['}  // namespace ' + n for n in reversed(ns.split('::'))] + ['']

    def add(n, macro=None, mark=None):
        line, text = function_text(cc, cls, n)
        if text is None:
            raise KeyError(q + '::' + n)
        text = re.sub(r'^IBLIS_\w+ ', '', text)
        if local and name in ('New', '~'):
            text = local_default(text, cls)
        text = qualify(text, ns, cls, n)
        if once:
            text = read_once(text, q, once if once is not True else ())
        if direct:          # the copies themselves: through a member the compiler picks other registers
            text = re.sub(r'WireFormatLite::Write(%s)ToArray' % '|'.join(k for k in ALIAS if 'IBLIS_KEPT_' + ALIAS[k] in defs),
                          lambda m: 'WireFormatLite_Write%sToArray' % ALIAS[m.group(1)], text)
        if mark:
            out.append('// ' + va)
        if n == 'MergeFrom':
            out.append('#line %d "%s"' % (line, original_path(base).replace('\\', '\\\\')))
        out.append((macro + ' ' if macro else '') + text)
        out.append('')

    if name in ('New', '~'):
        if name == 'New':
            add('SharedCtor', 'IBLIS_SHCTOR')
            add(cls, 'IBLIS_CTOR')
            # the constructor's vtable has the deleting destructor, which the judge compares as well
            if not any(d.startswith('IBLIS_DTOR') for d in defs):       # out of line: pb.h declares it, with its address
                add('SharedDtor', 'IBLIS_SHDTOR')
                add('~' + cls, 'IBLIS_DTOR')
            add('New', mark=True)
        else:
            if not any(d.startswith('IBLIS_DTOR') for d in defs):
                add('SharedDtor', 'IBLIS_SHDTOR')
                add('~' + cls, 'IBLIS_DTOR')
            out += ['// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)',
                    '%s::%s::%s() {}' % (ns, cls, cls), '', '// %s thunk vdtor:%s' % (va, q), '']
    else:
        for c in inline:        # a sub-message's own function, which link-time code generation inlined here
            f = BY_CLASS[c]['file'][:-6]
            sns, scls = c.rsplit('::', 1)
            text = function_text(open(os.path.join(PROTO, f + '.pb.cc'), encoding='utf-8').read(), scls, name)[1]
            text = read_once(text, c, once if once is not True else ()) if once else text
            out += ['// %s.pb.cc, inlined here by link-time code generation' % f.split('/')[-1],
                    '__forceinline ' + qualify(text, sns, scls, name), '']
        if name == '~' + cls:
            add('SharedDtor', 'IBLIS_SHDTOR')
        add(name, 'IBLIS_DTOR' if name == '~' + cls else None, mark=True)
    return '\n'.join(out).rstrip('\n') + '\n'


SYMBOLS = {}


def symbols(base):
    """The addresses of a generated file's own (unnamed-namespace) variables: build/proto_names.json "file_symbols"."""
    return NAMES['file_symbols'][base]


def load_paths():
    for b, p in NAMES.get('paths', {}).items():
        PATHS[b] = p


load_paths()
IMG = None
DTORS = {}      # message -> its destructor's matching variant, for New (main runs the destructors first)
TRIES = 0       # variants to try per function (--tries); 0: all
HINTS = {}      # va -> the variants to try first (--hints)


def work(va):
    e = NAMES['functions'][va_key(va)]
    first = None
    for x in [e] + e.get('also', [])[:5]:
        NAMES['functions'][va_key(va)] = dict(x, also=e.get('also', [])) if x is not e else e
        r = work_one(va)
        first = first or r
        if r[2] == 'EQUAL':
            NAMES['functions'][va_key(va)] = e
            return r
    NAMES['functions'][va_key(va)] = e
    return first


def kind_of(e):
    n = (e.get('name') or '').split('::')[-1]
    return '~' if e.get('kind') == 'deleting destructor' else 'destructor' if n.startswith('~') else n


def work_one(va):
    """(va, kind, status, variant index or first problem)"""
    global IMG
    import match
    if IMG is None:
        IMG = Image(settings()['image'])
    va = va_key(va)
    e = NAMES['functions'][va]
    kind = kind_of(e)
    d = os.path.join(WORK, '_protogen', short(va))
    os.makedirs(d, exist_ok=True)
    path = os.path.join(d, 'candidate.cpp')
    first = None
    variants = VARIANTS[kind]
    if kind == 'New':
        known = DTORS.get(e['message'])
        variants = [(a[0] + b[0], 0, max(a[2], b[2])) for b in ([VARIANTS['~'][known]] if known is not None else VARIANTS['~'])
                    for a in NEW if not (b[2] == 0 and a[2] and known is not None and b != ([], 0, 0) and 'IBLIS_DTOR ' + NOINLINE not in b[0])]
        if known is None:
            return va, kind, 'WAITS', 'its class\'s deleting destructor has no matching variant yet, and the vtable holds it'
    if kind == 'New' and 0x1406A3620 in calls(va):          # GetEmptyString, kept out of line
        variants = [(d + ['IBLIS_KEPT_EMPTY_STRING'], a, b) for d, a, b in variants]
    if kind == 'SerializeWithCachedSizesToArray':          # its calls say which field writers were kept; the others were inlined
        kept = ['IBLIS_KEPT_' + WRITERS[t] for t in dict.fromkeys(calls(va)) if t in WRITERS]
        variants = variants + [(['IBLIS_WRITER ' + FORCE] + kept + d, a, b) for d, a, b in variants if 'IBLIS_PLAIN' not in d]
    jobs = [(v, (), None) for v in variants]
    if kind in HELPER:
        try:
            w = ['IBLIS_WRITER ' + FORCE] + kept if kind.startswith('Serialize') else []
            bases = [w, []] if kind != 'MergePartialFromCodedStream' else [['IBLIS_PLAIN'], [], ['IBLIS_READ']]
            ways = tailored(va)
            if kind == 'MergePartialFromCodedStream':
                checks = enum_checks(va)
                pop = ['IBLIS_POP_LIMIT ' + FORCE]          # PopLimit too
                fast = 0x1409F12E0 in calls(va)            # ReadVarint32FromArray: the slow path of ReadVarint32 was inlined
                bases = [['IBLIS_READ'] + pop, []] if fast else [['IBLIS_PLAIN'], []]
                for l, b in ((0, bases[0]), (0, bases[1]), (1, bases[0])):
                    for decls, subs in ways:
                        for defs, adds in accessors(va, subs):
                            jobs.append(((b + defs + MSG(FORCE), 1, l), tuple(subs), decls, False, False, adds, checks))
                            if checks and l == 0:
                                jobs.append(jobs[-1][:-1] + ((),))
            helped = lambda decls: tuple(re.search(r'< ::([\w:]+)>', d).group(1) for d in decls)
            for b in bases:
                for decls, subs in ways:
                    for o in ((True, helped(decls), False) if kind != 'MergePartialFromCodedStream' else (False,)):
                        for straight in ((False, True) if len(b) > 1 else (False,)):
                            if o == ():
                                continue
                            jobs.append(((b + MSG(FORCE), 1, 0), tuple(subs), decls, o, straight))
            jobs += [((b + MSG(FORCE), 1, 1), tuple(subs), decls, False, False) for b in bases for decls, subs in ways]
        except (KeyError, ValueError, AttributeError, StopIteration) as x:
            print(va, 'not tailored: %s: %s' % (type(x).__name__, x), flush=True)
    if kind == 'Clear':
        pick = cleared(va)
        lists = repeated_messages(va, pick)
        n = calls(va).count(REPEATED_CLEAR)
        jobs = []
        if 0 < n < len(lists):                              # some lists' Clear called, others' inlined
            for some in itertools.islice(itertools.combinations(dict.fromkeys(lists), min(n, len(set(lists)))), 8):
                adds = ['template <> void RepeatedPtrField< ::%s>::Clear();   // 0x%016X' % (t, REPEATED_CLEAR) for t in some]
                jobs += [(([], 0, l), pick, None, False, False, adds) for l in (0, 1)]
        jobs += [(v, pick, None) for v in variants] + [(v, (), None) for v in variants if pick]
    order = sorted(range(len(jobs)), key=lambda i: (i not in HINTS.get(va, ()), kind in HELPER and jobs[i][2] is None))
    for i in order[:TRIES or None]:
        v, inline, decls, *how = jobs[i]
        try:
            text = draft(va, v, inline, decls, *how)
        except (KeyError, ValueError, AttributeError) as x:
            return va, kind, 'NO_DRAFT', '%s: %s' % (type(x).__name__, x)
        open(path, 'w', encoding='utf-8').write(text)
        try:
            r = match.run(va, path, IMG, log=False)
        except Exception as x:
            r = dict(status='ERROR', problems=['%s: %s' % (type(x).__name__, x)])
        if r['status'] == 'EQUAL':
            return va, kind, 'EQUAL', i
        p = (r['status'], ' | '.join(r['problems'][:3])[:400])
        if os.environ.get('VERBOSE'):
            print('   ', v, *p, flush=True)
        if first is None or p[0] == 'INCONSISTENT':
            first = p
    return (va, kind) + first


def apply(vas):
    """Replace verified sources with their generated ones, as tools/modernize.py does (the old one stays beside it)."""
    now = time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime())
    who = settings().get('name')
    for va in vas:
        dst = os.path.join(Q, 'matched', short(va))
        cand = os.path.join(dst, 'candidate.cpp')
        new = open(os.path.join(WORK, '_protogen', short(va), 'candidate.cpp'), encoding='utf-8').read()
        if not os.path.exists(cand) or open(cand, encoding='utf-8', errors='replace').read() == new:
            continue
        res = json.load(open(os.path.join(dst, 'result.json')))
        old = 'previous%d.cpp' % (len(res.get('reworks', [])) + 1)
        shutil.copy(cand, os.path.join(dst, old))
        open(cand, 'w', encoding='utf-8').write(new)
        res.setdefault('reworks', []).append(dict(contributor='protogen', chat=None, verified=now, verifier=who,
                                                  what=['Blizzard\'s own generated source (Source/Proto)'], replaced=old))
        json.dump(res, open(os.path.join(dst, 'result.json'), 'w'), indent=1)


def candidates(kind=None):
    for va, e in NAMES['functions'].items():
        k = kind_of(e)
        m = NAMES['messages'].get(e.get('message'))
        if k in VARIANTS and (not kind or k == kind or kind == 'New' and k == '~') and m and os.path.exists(os.path.join(PROTO, m['file'][:-6] + '.pb.cc')):
            yield va


def main():
    global TRIES
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('va', nargs='*')
    ap.add_argument('--all', action='store_true')
    ap.add_argument('--kind')
    ap.add_argument('--limit', type=int, default=0)
    ap.add_argument('--jobs', type=int, default=2)
    ap.add_argument('--out', help='write the results as JSON here')
    ap.add_argument('--hints', help='a JSON file of the variants to try first, by address; only its functions are drafted')
    ap.add_argument('--again', action='store_true', help='forget what earlier runs found')
    ap.add_argument('--tries', type=int, default=0, help='variants to try per function (default: all)')
    ap.add_argument('--retry', action='store_true', help='try again what did not match in earlier runs')
    ap.add_argument('--commit', action='store_true')
    a = ap.parse_args()
    TRIES = a.tries
    folded()
    todo = a.va or list(candidates(a.kind))
    if a.hints:
        HINTS.update({va_key(k): v for k, v in json.load(open(a.hints)).items()})
        todo = [v for v in todo if va_key(v) in HINTS]
    if a.limit:
        todo = todo[::max(1, len(todo) // a.limit)][:a.limit]
    log = os.path.join(WORK, '_protogen', 'results.jsonl')      # what earlier runs found; --again ignores it
    old = {}
    if os.path.exists(log) and not a.again and not a.va:
        old = {r[0]: r for r in map(json.loads, open(log))}
        old = {k: r for k, r in old.items() if r[2] == 'EQUAL' or r[2] != 'WAITS' and not a.retry}
    os.makedirs(os.path.dirname(log), exist_ok=True)
    if os.path.exists(log):
        EQUAL[:] = [k for k, r in {r[0]: r for r in map(json.loads, open(log))}.items() if r[2] == 'EQUAL']
    msg = lambda va: NAMES['functions'][va_key(va)]['message']
    is_dtor = lambda va: NAMES['functions'][va_key(va)].get('kind') == 'deleting destructor'
    if a.va:            # New needs its class's destructor
        need = {msg(v) for v in todo if NAMES['functions'][va_key(v)].get('name', '').endswith('::New')}
        todo = [v for v, e in NAMES['functions'].items() if e.get('message') in need and is_dtor(v) and v not in map(va_key, todo)] + todo
    stats, res = {}, []
    t0 = time.time()
    for part in ([v for v in todo if is_dtor(v)], [v for v in todo if not is_dtor(v)]):
        fresh = [v for v in part if va_key(v) not in old]
        for r in [old[va_key(v)] for v in part if va_key(v) in old]:
            res.append(tuple(r))
        for r in res:
            if r[1] == '~' and r[2] == 'EQUAL':
                DTORS[msg(r[0])] = r[3]
        if not fresh:
            continue
        with Pool(min(a.jobs, len(fresh))) as pool, open(log, 'a') as f:
            for i, r in enumerate(pool.imap_unordered(work, fresh)):
                res.append(r)
                if r[1] == '~' and r[2] == 'EQUAL':
                    DTORS[msg(r[0])] = r[3]
                f.write(json.dumps(r) + '\n')
                f.flush()
                if a.va:
                    print(*r, flush=True)
                if i % 250 == 249:
                    print('%d/%d %.0fs %d equal' % (i + 1, len(fresh), time.time() - t0, sum(x[2] == 'EQUAL' for x in res)), flush=True)
    for r in res:
        stats.setdefault(r[1], {}).setdefault(r[2], 0)
        stats[r[1]][r[2]] += 1
    if a.out:
        json.dump(res, open(a.out, 'w'))
    for k, v in sorted(stats.items()):
        print(k, v)
    good = [r[0] for r in res if r[2] == 'EQUAL']
    have = [v for v in good if os.path.exists(os.path.join(Q, 'matched', short(v), 'candidate.cpp'))]
    print('%d equal: %d verified already, %d open' % (len(good), len(have), len(good) - len(have)))
    if a.commit:
        for i in range(0, len(have), 200):
            b = have[i:i + 200]
            commit_and_push(['queue/matched'], 'protogen: %d verified sources are now Blizzard\'s own generated code' % len(b),
                            lambda b=b: apply(b), tries=40)


if __name__ == '__main__':
    main()
