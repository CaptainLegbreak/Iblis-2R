#!/usr/bin/env python3
"""Build Source/Include/D2R/Structs.h: the D2R x64 struct members that verified functions prove.

  headers.py            regenerate the header from queue/matched/*/candidate.cpp
  headers.py --check    exit 1 if two verified functions disagree about a member

A member is proved when a verified function's body uses it: the match shows the compiler put it at the offset the
original uses. Members a candidate declares but never touches prove nothing and are left out. The header lists every
proved member at its offset, pads the gaps it knows nothing about, and names the function that proved each member,
so a new candidate can copy the parts it needs (candidates stay self-contained).

The new header is compiled before it takes the place of the old one: when it doesn't compile, the old one stays and the
exit code isn't 0 (tools/headers_test.py).
"""
import argparse, collections, json, os, re, shutil, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
from codex_convert import blocks

BUILTIN = {'int', 'unsigned', 'char', 'short', 'long', 'float', 'double', 'bool', 'void', 'signed', '__int64', '__int32',
           'size_t', 'wchar_t', 'uint8_t', 'uint16_t', 'uint32_t', 'uint64_t', 'int8_t', 'int16_t', 'int32_t', 'int64_t',
           'BYTE', 'WORD', 'DWORD', 'BOOL'}
# <stdint.h>'s fixed-width types: most sources take them from that header, which Structs.h doesn't include, and a source's
# own typedef of one goes in first
STDINT = {'%sint%d_t' % (u, n): 'typedef %s %sint%d_t;' % (t, u, n) for n, s, w in (
    (8, 'signed char', 'unsigned char'), (16, 'short', 'unsigned short'), (32, 'int', 'unsigned int'),
    (64, 'long long', 'unsigned long long')) for u, t in (('', s), ('u', w))}
OUT = os.path.join(ROOT, 'Source', 'Include', 'D2R', 'Structs.h')
# protobuf's scalar typedefs (google/protobuf/stubs/common.h on MSVC); the header includes no protobuf header
PB_SCALARS = {'int32': '__int32', 'int64': '__int64', 'uint32': 'unsigned __int32', 'uint64': 'unsigned __int64'}


def plain_decl(decl):
    """decl with protobuf's scalar typedefs spelled as built-in types."""
    return re.sub(r'(?:::)?\bgoogle::protobuf::(u?int(?:32|64))\b', lambda m: PB_SCALARS[m.group(1)], decl)


SCALAR_WORDS = {'int', 'unsigned', 'char', 'short', 'long', 'float', 'double', 'bool', 'signed', '__int64', '__int32', 'wchar_t'}


def scalar_alias(text, name):
    """The built-in type an alias is another name for ('unsigned long long' for `using Size = unsigned long long;`), or
    None."""
    m = (re.match(r'^using\s+%s\s*=\s*([\w\s]+);$' % name, text) or re.match(r'^typedef\s+([\w\s]+?)\s+%s\s*;$' % name, text))
    words = m.group(1).split() if m else []
    return ' '.join(words) if words and set(words) <= SCALAR_WORDS else None


def spell_out(decl, name, scalar):
    """decl with the type `name` written as the built-in type it stands for; a member called `name` keeps its name."""
    return re.sub(r'\b%s\b(?=\s*[*&,)]|\s+\w)' % name, scalar, decl)


def opaque(decl):
    """True when the header cannot spell decl: a template, a namespaced type it declares nowhere, or a named
    array bound."""
    if '<' in decl or re.search(r'\[[^\]]*[A-Za-z_][^\]]*\]\s*;$', re.sub(r'0[xX][0-9A-Fa-f]+', '0', decl)):
        return True     # an array bound the header cannot evaluate (zlib's HEAP_SIZE, D_CODES)
    return bool(re.search(r'\w::\w|^\s*(?:const\s+)?::', re.sub(r'\w+\s*::\s*\*', '', decl)))


def members(block):
    """[(name, declaration line)] of a struct body's direct and anonymous-union members."""
    out = []
    for line in block.split('{', 1)[1].rsplit('}', 1)[0].splitlines():
        code = re.sub(r'//.*', '', line).strip()
        m = re.match(r'^([\w\s\*:<>,]+?[\s\*]+)(\w+)\s*(\[[^\]]*\])?\s*;$', code)
        if m and not code.startswith(('struct ', 'union ', 'enum ')) or (m and '*' in code):
            decl = code
            if ',' in decl and '<' not in decl.split(',', 1)[0]:
                mm = re.match(r'^(.+?[\s\*])\w+\s*,', decl)
                if mm:
                    decl = mm.group(1) + m.group(2) + ';'
            out.append((m.group(2), decl))
    return out


CACHE = os.path.join(ROOT, 'build', '.member_probes.json')     # source sha -> probe results (git-ignored)


_CACHE_DATA = None
_CACHE_DIRTY = 0


def _cache():
    global _CACHE_DATA
    if _CACHE_DATA is None:
        try:
            _CACHE_DATA = json.load(open(CACHE))
        except (OSError, ValueError):
            _CACHE_DATA = {}
    return _CACHE_DATA


def _flush_cache():
    """Write the cache so parallel processes (verify.py --jobs N runs match.py's probes side by side) keep each
    other's entries: under a lock, merged with what is on disk, written to a temporary file and moved into place, so
    a reader never sees half a file."""
    global _CACHE_DIRTY
    if _CACHE_DATA is None or not _CACHE_DIRTY:
        return
    import fcntl
    with open(CACHE + '.lock', 'w') as lk:
        fcntl.flock(lk, fcntl.LOCK_EX)
        try:
            disk = json.load(open(CACHE))
        except (OSError, ValueError):
            disk = {}
        disk.update(_CACHE_DATA)
        _CACHE_DATA.update(disk)
        tmp = '%s.%d.tmp' % (CACHE, os.getpid())
        with open(tmp, 'w') as f:
            json.dump(disk, f)
        os.replace(tmp, CACHE)
    _CACHE_DIRTY = 0


def probe(src, tag='probe'):
    """The struct members a unit's code uses, with the offsets and sizes its compiler gives them:
    [(struct, member, offset, size, declaration)]. None if the probe does not compile. Cached by source hash."""
    import hashlib
    key = hashlib.sha256(src.encode()).hexdigest()
    cache = _cache()
    if key in cache:
        return [tuple(x) for x in cache[key]] if cache[key] is not None else None
    structs = {n: b for n, (k, b) in blocks(src).items() if k in ('struct', 'union')}
    result = []
    code = src
    for n, b in structs.items():
        code = code.replace(b, '')
    used = set(re.findall(r'(?:->|\.)\s*(\w+)', code)) | set(re.findall(r'offsetof\s*\(\s*\w+\s*,\s*(\w+)', code))
    probes = [(n, f, decl) for n, b in structs.items() for f, decl in members(b) if f in used]
    if probes:
        tmp = os.path.join('/tmp', 'iblis_headers')
        os.makedirs(tmp, exist_ok=True)
        lines = [src]
        for k, (n, f, _) in enumerate(probes):
            lines.append('extern "C" const int iblis_off_%d = (int)__builtin_offsetof(%s, %s);' % (k, n, f))
            lines.append('extern "C" const int iblis_size_%d = (int)sizeof(((%s*)0)->%s);' % (k, n, f))
        p = os.path.join(tmp, tag + '.cpp')
        open(p, 'w').write('\n'.join(lines))
        ok, out = compile_unit(p, os.path.join(tmp, tag + '.obj'))
        if not ok:
            result = None
        else:
            obj = Obj(os.path.join(tmp, tag + '.obj'))
            val = {}
            for sym in obj.symbols.values():
                m = re.match(r'iblis_(off|size)_(\d+)$', sym['name'])
                if m and sym['sec'] > 0:
                    val[(m.group(1), int(m.group(2)))] = struct.unpack_from('<i', obj.sections[sym['sec'] - 1]['data'], sym['value'])[0]
            for k, (n, f, decl) in enumerate(probes):
                if ('off', k) in val:
                    result.append((n, f, val[('off', k)], val.get(('size', k)), decl))
    cache = _cache()
    cache[key] = result
    global _CACHE_DIRTY
    _CACHE_DIRTY += 1
    if _CACHE_DIRTY >= 100:
        _flush_cache()
    return result


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--check', action='store_true')
    a = ap.parse_args()
    proved = collections.defaultdict(dict)      # struct -> member -> (offset, size, decl, va)
    conflicts, aliases, alias_from = [], {}, {}
    scalars = {}                                # va -> {alias: the built-in type it means in that source}
    mdir = os.path.join(ROOT, 'queue', 'matched')
    tmp = os.path.join('/tmp', 'iblis_headers')
    os.makedirs(tmp, exist_ok=True)
    for d in sorted(os.listdir(mdir)):
        src_path = os.path.join(mdir, d, 'candidate.cpp')
        if not os.path.exists(src_path):
            continue
        src = open(src_path).read()
        structs = {n: b for n, (k, b) in blocks(src).items() if k in ('struct', 'union')}
        for m in re.finditer(r'^\s*(using\s+(\w+)\s*=[^;]+;|typedef\s+[^;{]+;)', src, re.M):
            t = m.group(1).strip()
            fp = re.search(r'\(\s*(?:__\w+\s*)?(?:\w+::)?\*\s*(\w+)\s*\)\s*\(', t)      # typedef R (*Name)(...), R (C::*Name)(...)
            ft = re.search(r'^typedef\s+.+?\b(\w+)\s*\(', t) if t.startswith('typedef') and not fp else None      # typedef R Name(...)
            tail = re.findall(r'(\w+)\s*(?:\[[^\]]*\])?\s*;$', t)
            name = m.group(2) or (fp.group(1) if fp else ft.group(1) if ft else tail[0] if tail else '')
            if not name:
                continue
            bare = re.match(r'^typedef\s+(\w+)\s+(\w+)\s*;$', t)          # typedef _iobuf FILE; needs the struct keyword
            if bare and bare.group(1) not in BUILTIN:                       # in the header, which declares no _iobuf
                t = 'typedef struct %s %s;' % (bare.group(1), bare.group(2))
            # a type from a namespace (`using Storage = entt::basic_storage<...>;`): the header includes no library and
            # declares no namespace, so it could not compile it. A member of that type gets a size-only definition below
            if set(re.findall(r'\b([A-Za-z_]\w*)\s*::(?!\s*\*)', t)) - set(structs):
                continue
            # an array of a type the source gets from the C library (0x1409DA9E0's `typedef SETJMP_FLOAT128 jmp_buf[16];`):
            # the header doesn't include it, so a member of that type gets a size-only definition too
            arr = re.match(r'^typedef\s+(\w+)\s+\w+\s*\[[^\]]*\]\s*;$', t)
            if arr and arr.group(1) not in BUILTIN and arr.group(1) not in structs and \
                    not re.search(r'\b(?:using\s+%s\s*=|typedef\b[^;{]*\b%s\s*;)' % (arr.group(1), arr.group(1)), src):
                continue
            if scalar_alias(t, name):
                scalars.setdefault(d, {})[name] = scalar_alias(t, name)
            if name not in aliases:
                aliases[name], alias_from[name] = t, d
        if not structs:
            continue
        found = probe(src)
        if found is None:
            print('%s: probe did not compile, skipped' % d)
            continue
        for n, f, off, size, decl in found:
            decl = plain_decl(decl)
            if ',' in decl and '<' not in decl.split(',', 1)[0]:
                mm = re.match(r'^(.+?[\s\*])\w+\s*,', decl)
                if mm:
                    decl = mm.group(1) + f + ';'
            old = proved[n].get(f)
            if old and old[0] != off:
                conflicts.append('%s::%s at 0x%X (%s) and 0x%X (0x%s)' % (n, f, old[0], old[3], off, d))
                continue
            proved[n].setdefault(f, (off, size, decl, '0x%016X' % int(d, 16)))
    for name, t in STDINT.items():      # declared below only when something in the header is written with it
        if name not in aliases:
            aliases[name], alias_from[name] = t, None
    _flush_cache()
    json.dump({n: {f: [o, sz, decl, va] for f, (o, sz, decl, va) in mem.items()} for n, mem in proved.items()},
              open(os.path.join(ROOT, 'build', 'members.json'), 'w'), indent=0, sort_keys=True)
    # one source's other name for a built-in type can be another's struct (`Size`: unsigned long long in most, a width and a
    # height in 0x14031FCB0). The header can only declare the struct, so a member keeps the built-in type its own source means
    for n, mem in proved.items():
        for f, (o, sz, decl, va) in list(mem.items()):
            for name, scalar in scalars.get('%09X' % int(va, 16), {}).items():
                if name in proved:
                    mem[f] = (o, sz, spell_out(decl, name, scalar), va)
                    decl = mem[f][2]
    for al in aliases:
        for name, scalar in scalars.get(alias_from[al], {}).items():
            if name in proved and name != al:
                aliases[al] = spell_out(aliases[al], name, scalar)
    for c in conflicts:
        print('CONFLICT ' + c)
    if a.check:
        sys.exit(1 if conflicts else 0)

    # by-value members need their type defined first; a type nothing proves gets a size-only definition
    byval, sizes_only = collections.defaultdict(set), {}
    for n, mem in proved.items():
        for f, (o, sz, decl, va) in mem.items():
            m = re.match(r'^(?:const\s+|struct\s+|union\s+)*(\w+)\s+\w+\s*(\[([^\]]*)\])?\s*;$', decl)
            if m and '*' not in decl and m.group(1) not in BUILTIN:
                t = m.group(1)
                byval[n].add(t)
                if t not in proved and t not in aliases:
                    count = int(m.group(3), 0) if m.group(3) and re.match(r'^(0x[0-9A-Fa-f]+|\d+)$', m.group(3)) else 1
                    sizes_only.setdefault(t, (sz // max(count, 1), va))
    order, seen = [], set()

    def visit(n):
        if n in seen:
            return
        seen.add(n)
        for t in sorted(byval.get(n, ())):
            visit(t)
        order.append(n)
    for n in sorted(set(proved) | set(sizes_only)):
        visit(n)
    names = [n for n in order if n in proved or n in sizes_only]
    refs = set()
    TYPE_WORDS = {'const', 'struct', 'union', 'enum', 'class', 'volatile', 'unsigned', 'signed', 'long', 'short', 'int',
                  'char', 'float', 'double', 'bool', 'void', 'wchar_t', 'mutable'}
    known = set(names) | set(aliases) | BUILTIN | TYPE_WORDS

    def undeclared(decl):
        """True when a member holds by value a type the header neither defines nor aliases (an enum or a struct
        declared only in its candidate, like eState): the header could not compile it, so it keeps the bytes."""
        if '(' in decl:
            return False        # a function pointer: its parameter types are forward-declared below
        code = re.sub(r'\[[^\]]*\]', '', decl).rstrip(';').strip()
        m = re.match(r'^(.*?)\b[A-Za-z_]\w*\s*$', code)
        typ = m.group(1) if m else code
        if '*' in typ or '&' in typ:
            return False        # a pointer or reference: a forward declaration is enough
        return any(w not in known for w in re.findall(r'[A-Za-z_]\w*', typ))

    def hidden(decl):
        return opaque(decl) or undeclared(decl)
    body = ['#pragma once',
            '// D2R build 95032 x64 struct members proved by verified functions. Generated by tools/headers.py from',
            '// queue/matched; do not edit by hand. Each member names the verified function whose match proves its',
            '// offset. Gaps are unknown bytes, not unused ones. Copy what a candidate needs: candidates stay',
            '// self-contained, so nothing includes this file yet.', '']
    defs = []
    for n in names:
        if n not in proved:
            sz, va = sizes_only[n]
            defs.append('struct %s\n{\n    char _unk0x00[0x%X];                           // size only, from %s\n};' % (n, sz, va))
            continue
        mem = sorted(proved[n].items(), key=lambda x: (x[1][0], x[0]))
        lines, pos, i = ['struct %s' % n, '{'], 0, 0
        while i < len(mem):
            off = mem[i][1][0]
            group = [m for m in mem if m[1][0] == off]
            i += len(group)
            if off > pos:
                lines.append('    char _unk0x%02X[0x%X];' % (pos, off - pos))
            elif off < pos:     # overlaps the previous member: put it in a union with it would need more evidence
                lines.append('    // overlapping member at 0x%X: %s (from %s)' % (off, group[0][1][2], group[0][1][3]))
                continue
            if len(group) > 1:
                lines.append('    union')
                lines.append('    {')
                for f, (o, sz, decl, va) in group:
                    shown = ('char %s[0x%X];' % (f, sz)) if hidden(decl) else decl
                    lines.append('        %-44s // +0x%02X  %s%s' % (shown, o, va, ': ' + decl if shown != decl else ''))
                lines.append('    };')
            else:
                f, (o, sz, decl, va) = group[0]
                if hidden(decl):
                    # a template or namespaced type the header does not define: keep the bytes, name the member in
                    # the comment
                    lines.append('    %-48s // +0x%02X  %s: %s' % ('char %s[0x%X];' % (f, sz), o, va, decl))
                else:
                    lines.append('    %-48s // +0x%02X  %s' % (decl, o, va))
            for f, (o, sz, decl, va) in group:
                if hidden(decl):
                    continue
                refs |= set(re.findall(r'\b([A-Za-z_]\w*)\s*\*', decl)) - BUILTIN - {'const', 'struct', 'union', 'volatile'}
                if '(' in decl:     # a function pointer member: every type its parameters name needs a declaration
                    for prm in decl.rsplit('(', 1)[1].split(')', 1)[0].split(','):
                        words = re.findall(r'[A-Za-z_]\w*', prm)
                        if len(words) > 1 and re.search(r'[A-Za-z_]\w*\s*$', prm):
                            words = words[:-1]      # the parameter's own name
                        refs |= set(words) - known
            pos = off + max(sz for _, (o, sz, _, _) in group)
        lines.append('};')
        defs.append('\n'.join(lines))
    if conflicts:
        body += ['// Name conflicts: two verified functions call different offsets by the same member name, so one of',
                 '// the names is wrong. The first one seen is kept below; rename the other candidate\'s member.'] + \
                ['//   ' + c for c in conflicts] + ['']
    name_set = set(names)
    words = {w for d in defs for w in re.findall(r'\w+', d)}
    alias_roots = sorted(a for a in aliases if a not in name_set and a in words)

    def alias_deps(a):
        named = set(re.findall(r'\w+', aliases[a]))
        return [b for b in aliases if b != a and b not in name_set and b in named]
    used_alias, alias_seen = [], set()

    def visit_alias(a):
        if a in alias_seen:
            return
        alias_seen.add(a)
        for b in sorted(alias_deps(a)):
            visit_alias(b)
        used_alias.append(a)
    for a in alias_roots:
        visit_alias(a)
    # a struct an alias names (a function pointer's by-value or pointer parameter) needs at least a declaration
    # (0x1407D8720's callback takes sub_00000001407D8720_Argument by value, a struct with no proven members)
    WORDS = {'const', 'struct', 'union', 'enum', 'void', 'unsigned', 'signed', 'long', 'short', 'int', 'char', 'float',
             'double', 'bool', 'typedef', 'volatile', 'wchar_t'}
    for a in used_alias:
        t = aliases[a]
        refs |= (set(re.findall(r'\b([A-Za-z_]\w*)\s*(?:\*|&)', t)) |
                 set(re.findall(r'\b([A-Za-z_]\w*)\s*::\s*\*', t)) |
                 set(re.findall(r'^typedef\s+([A-Za-z_]\w*)\s+\(\s*\*', t)) |
                 set(re.findall(r'[(,]\s*(?:const\s+)?([A-Za-z_]\w*)\s+[A-Za-z_]\w*\s*(?=[,)])', t))) - BUILTIN - WORDS - set(aliases)
    refs -= set(used_alias)
    body += ['struct %s;' % r for r in sorted(refs | set(names))] + [''] + [aliases[a] for a in used_alias] + [''] + ['\n\n'.join(defs), '']
    # compiled from a folder of its own first: #include "..." looks beside the including file before Source/Include
    new = os.path.join(tmp, 'new', 'D2R', 'Structs.h')
    os.makedirs(os.path.dirname(new), exist_ok=True)
    open(new, 'w').write('\n'.join(body))
    t = os.path.join(tmp, 'new', 'selfcheck.cpp')
    open(t, 'w').write('#include "D2R/Structs.h"\nint iblis_header_selfcheck;\n')
    ok, out = compile_unit(t, os.path.join(tmp, 'selfcheck.obj'))
    if not ok:
        die('the generated header does not compile, so %s stays as it was:\n' % os.path.relpath(OUT, ROOT) + '\n'.join(l for l in out.splitlines() if 'error' in l)[:2000])
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    shutil.copyfile(new, OUT)
    print('%s: %d structs, %d members%s' % (os.path.relpath(OUT, ROOT), len(names), sum(len(v) for v in proved.values()),
                                           ', %d conflicts' % len(conflicts) if conflicts else ''))


if __name__ == '__main__':
    main()
