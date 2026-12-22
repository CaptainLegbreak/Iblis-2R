#!/usr/bin/env python3
"""Owner side: bring verified sources up to the current standard without changing a byte of what they compile to.

  modernize.py [--limit N] [--jobs N] [--commit] [--only stl|names]

For every verified unit (queue/matched/<VA>/candidate.cpp):
  stl    the toolset's headers instead of local imitations: a unit's own unmarked declarations of memcpy, memset,
         memmove, memcmp, strlen (and their `#pragma intrinsic`) become `#include <cstring>`; its own placement
         operator new becomes `#include <new>`; its own declarations of compiler intrinsics (_Interlocked*,
         _ReadWriteBarrier, __debugbreak, ...) become `#include <intrin.h>`.
  names  callees and globals the verified tree has since named take that name (consistency.check's "is NAME in the
         verified tree; declare it under that name").
  alloc  the default allocator as the classes in Source/Include/D2R/Allocator.h, not a unit's own stubs
  types  structs renamed to the name their type cluster takes (build/type_unify.json, tools/typeunify.py)
  protos declarations whose prototype the tree has since settled take the tree's declaration (from build/registry.json,
         with a forward declaration of each struct it names that the unit lacks).
A changed unit is recompiled by match.py's judge: it is kept only if it is still EQUAL (the same bytes) and agrees
with the verified tree, or disagrees less than before; otherwise the verified source stays as it is. A kept change replaces candidate.cpp, keeps the
source it replaced as previous<n>.cpp, and is recorded in result.json "reworks" (contributor "modernize"); the
match's own contributor, chat and verification stay. --commit commits and pushes in batches of 200.
"""
import argparse, json, os, re, shutil, sys, time
from multiprocessing import Pool
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *

CSTR = ('memcpy', 'memset', 'memmove', 'memcmp', 'strlen', 'strcmp', 'strncmp', 'strcpy', 'strcat', 'strchr')
INTRIN = r'(_Interlocked\w+|_ReadWriteBarrier|_ReadBarrier|_WriteBarrier|__debugbreak|_BitScanForward64|' \
         r'_BitScanReverse64|_BitScanForward|_BitScanReverse|__popcnt64|__popcnt|_rotl64|_rotr64|_rotl|_rotr|' \
         r'__rdtsc|_mm_pause|__cpuid|__cpuidex|_byteswap_ulong|_byteswap_uint64|_byteswap_ushort|__faststorefence|' \
         r'_mul128|_umul128|__shiftleft128|__shiftright128|_AddressOfReturnAddress|_ReturnAddress)'


def add_include(text, header):
    if re.search(r'#\s*include\s*<%s>' % re.escape(header), text):
        return text
    lines = text.split('\n')
    # after the last leading #include / comment block line at the top, else at the very top
    at = 0
    for i, l in enumerate(lines[:60]):
        if re.match(r'\s*#\s*include\b', l):
            at = i + 1
    if at == 0:
        while at < len(lines) and (lines[at].startswith('//') and 'iblis:' not in lines[at] or not lines[at].strip()):
            at += 1
        # keep "// iblis: std:c++17" and leading prose above the include
        lines.insert(at, '#include <%s>' % header)
        if at + 1 < len(lines) and lines[at + 1].strip():
            lines.insert(at + 1, '')
    else:
        lines.insert(at, '#include <%s>' % header)
    return '\n'.join(lines)


def stl(text):
    did = []
    # C string functions declared by hand, without a marker
    pat = re.compile(r'^[ \t]*extern\s+"C"\s+[\w\s\*]*?\b(%s)\s*\([^;]*\)\s*(noexcept\s*)?;[ \t]*(//(?!\s*0x)[^\n]*)?\n'
                     % '|'.join(CSTR), re.M)
    if pat.search(text):
        names = set(m.group(1) for m in pat.finditer(text))
        text = pat.sub('', text)
        text = re.sub(r'^[ \t]*#\s*pragma\s+intrinsic\s*\(\s*(%s)\s*\)[ \t]*\n' % '|'.join(names), '', text, flags=re.M)
        text = add_include(text, 'cstring')
        did.append('cstring')
    # placement new, one line or a block
    one = re.compile(r'^[ \t]*(\[\[nodiscard\]\]\s*)?inline\s+void\s*\*\s*(__cdecl\s+)?operator\s+new\s*\(\s*(size_t|unsigned long long)'
                     r'\s*\w*\s*,\s*void\s*\*\s*\w*\s*\)\s*(noexcept)?\s*\{[^{}\n]*\}[ \t]*\n', re.M)
    block = re.compile(r'^[ \t]*(\[\[nodiscard\]\]\s*)?inline\s+void\s*\*\s*(__cdecl\s+)?operator\s+new\s*\(\s*(size_t|unsigned long long)'
                       r'\s*\w*\s*,\s*void\s*\*\s*\w*\s*\)\s*(noexcept)?\s*\n\s*\{[^{}]*\}[ \t]*\n', re.M)
    if one.search(text) or block.search(text):
        text = block.sub('', one.sub('', text))
        text = add_include(text, 'new')
        did.append('new')
    # compiler intrinsics declared by hand
    ipat = re.compile(r'^[ \t]*(extern\s+"C"\s+)?[\w\s\*]*?\b%s\s*\([^;{]*\)\s*;[ \t]*\n' % INTRIN, re.M)
    if ipat.search(text):
        text = ipat.sub(lambda m: '' if '//' not in m.group(0) or not re.search(r'//\s*0x', m.group(0)) else m.group(0), text)
        text = re.sub(r'^[ \t]*#\s*pragma\s+intrinsic\s*\(\s*%s\s*\)[ \t]*\n' % INTRIN, '', text, flags=re.M)
        text = add_include(text, 'intrin.h')
        did.append('intrin.h')
    return text, did


def names(path, text):
    import consistency
    open(path, 'w').write(text)
    renames = {}
    lines = text.split('\n')
    for p in consistency.check(path):
        m = re.match(r'.*?:(\d+): (0x[0-9A-Fa-f]+) is (\S+) in the verified tree; declare it under that name', p)
        if not m:
            continue
        line = lines[int(m.group(1)) - 1].split('//')[0]
        n = re.search(r'([A-Za-z_]\w*)\s*(\(|;|\[|=)', line)
        want = m.group(3).split('::')[-1]
        if want == 'default_instance_':     # every message has one: outside its class it takes the class's name along
            want = next((x for x in consistency.blizzard_names().get(va_key(m.group(2)), ()) if x != want and x.endswith('_default_instance_')), want)
        if n and n.group(1) != want:
            renames[n.group(1)] = want
    for a, b in renames.items():
        text = re.sub(r'\b%s\b' % re.escape(a), b, text)
    return text, (['names'] if renames else [])


BUILTIN = {'void', 'char', 'short', 'int', 'long', 'float', 'double', 'bool', 'unsigned', 'signed', 'const', 'volatile',
           'struct', 'class', 'enum', 'size_t', 'wchar_t', '__int64', '__int8', '__int16', '__int32', 'int8_t', 'int16_t',
           'int32_t', 'int64_t', 'uint8_t', 'uint16_t', 'uint32_t', 'uint64_t', 'auto', 'std', 'noexcept', '__cdecl',
           '__stdcall', '__fastcall', 'operator'}


def protos(path, text):
    """Declarations whose prototype the verified tree has settled differently take the tree's declaration (with a
    forward declaration of each struct it names that the unit does not have); the judge then says whether every use
    in the unit still compiles to the same bytes."""
    import consistency
    open(path, 'w').write(text)
    reg = consistency.registry()
    lines = text.split('\n')
    changed = False
    for p in sorted(consistency.check(path), key=lambda p: -int((re.match(r'.*?:(\d+):', p) or [0, 0])[1] or 0)):
        m = re.match(r'.*?:(\d+): (function|global) (\S+) is declared .* here but .* by its (definition|declarations)', p)
        if not m:
            continue
        ln = int(m.group(1)) - 1
        line = lines[ln]
        mk = re.search(r'//\s*(0x[0-9A-Fa-f]{9,16})', line)
        if not mk or '::' in m.group(3):
            continue
        va = va_key(mk.group(1))
        e = (reg['functions'] if m.group(2) == 'function' else reg['data']).get(va)
        if not e or not e.get('text'):
            continue
        new = e['text'].strip()
        if m.group(2) == 'global' and not new.startswith('extern'):
            new = 'extern ' + new
        indent = re.match(r'\s*', line).group(0)
        lines[ln] = indent + new + '   // ' + va
        have = set(re.findall(r'\b(?:struct|class|union|enum)\s+(\w+)', '\n'.join(lines))) | \
               set(re.findall(r'\btypedef\b[^;]*\b(\w+)\s*;', '\n'.join(lines))) | set(re.findall(r'\busing\s+(\w+)\s*=', '\n'.join(lines)))
        fwd = [t for t in dict.fromkeys(re.findall(r'\b([A-Za-z_]\w*)\s*[\*&]', e['text']))
               if t not in BUILTIN and t not in have]
        for t in reversed(fwd):
            lines.insert(ln, indent + 'struct %s;' % t)
        changed = True
    return '\n'.join(lines), (['protos'] if changed else [])


_TYPES = None


def types(text):
    """Rename a unit's structs to the name their type cluster takes (build/type_unify.json, tools/typeunify.py)."""
    global _TYPES
    if _TYPES is None:
        _TYPES = {}
        try:
            for c in json.load(open(os.path.join(ROOT, 'build', 'type_unify.json')))['clusters']:
                for n in c['names']:
                    if n != c['name']:
                        _TYPES[n] = c['name']
        except OSError:
            pass
    did = []
    for old in sorted(set(re.findall(r'\b(?:struct|class)\s+([A-Za-z_]\w*)', text))):
        new = _TYPES.get(old)
        if not new or re.search(r'\b' + re.escape(new) + r'\b', text):
            continue
        text = re.sub(r'\b' + re.escape(old) + r'\b', new, text)
        did.append(f'type {old} -> {new}')
    return text, did


ALLOC_SLOTS = ['~', 'Allocate', 'Reallocate', 'Slot3', 'Free', 'GetSize']


def _block(text, start):
    """The end of the brace block that opens at or after start (index after its closing brace and any ';')."""
    i = text.index('{', start)
    depth = 0
    for j in range(i, len(text)):
        depth += text[j] == '{'
        depth -= text[j] == '}'
        if not depth:
            j += 1
            while j < len(text) and text[j] in ' \t;':
                j += 1
            return j
    raise ValueError


def alloc(text):
    """The default allocator as Blizzard's classes (Source/Include/D2R/Allocator.h) instead of a unit's own stubs:
    IAllocator's numbered slots take their names, and the hand-written vtable store becomes placement new."""
    if 'D2R/Allocator.h' in text or not re.search(r'=\s*g_0000000141788AB8\s*;', text) \
            or '0x0000000141F2E780' not in text:
        return text, []
    text, pre = stl(text)     # a unit's own placement new would collide with <new>
    m = re.search(r'^.*\b(\w+)\s*\*\s*g_0000000141F2E780\s*;.*$', text, re.M)
    d = re.search(r'^.*\b(\w+)\s+g_0000000141F2E6B8\s*;.*$', text, re.M)
    if not m or not d:
        return text, []
    itype, dtype = m.group(1), d.group(1)
    # the unit's interface: slot names in declaration order
    si = re.search(r'^(?:struct|class)\s+' + re.escape(itype) + r'\b[^;{]*\{', text, re.M)
    if not si:
        return text, []
    end = _block(text, si.start())
    body = text[si.start():end]
    slots = re.findall(r'virtual\s+[^;(]*?(~?\w+)\s*\(', body)
    if len(slots) > 6 or any(n.startswith('~') for n in slots):
        return text, []
    ren = {n: ALLOC_SLOTS[i] for i, n in enumerate(slots) if i and n != ALLOC_SLOTS[i]}
    if slots and re.search(r'(->|\.)\s*' + re.escape(slots[0]) + r'\s*\(', text):
        return text, []     # a call through slot 0 is the virtual destructor: leave it to a person
    cut = [(si.start(), end)]
    sd = re.search(r'^(?:struct|class)\s+' + re.escape(dtype) + r'\b[^;{]*\{', text, re.M)
    if sd:
        cut.append((sd.start(), _block(text, sd.start())))
    # the install helper: the inline function whose body stores the vtable
    st = re.search(r'=\s*g_0000000141788AB8\s*;', text)
    helper = None
    for f in re.finditer(r'^(?:static\s+)?(?:__forceinline|inline)\s+[\w:]+\s*\*\s*(\w+)\s*\(\s*(?:void)?\s*\)\s*\{',
                         text, re.M):
        e = _block(text, f.start())
        if f.start() < st.start() < e:
            helper = f.group(1)
            # its comment lines just above go with it
            b = f.start()
            while True:
                prev = text.rfind('\n', 0, b - 1)
                line = text[prev + 1:b].strip()
                if line.startswith('//'):
                    b = prev + 1
                else:
                    break
            cut.append((b, e))
    if not helper:
        return text, []
    for g in ('g_0000000141788AB8', 'g_0000000141F2E6B8', 'g_0000000141F2E780'):
        for x in re.finditer(r'^.*\b' + g + r'\b[^\n]*;\s*//\s*0x[0-9A-Fa-f]{16}[^\n]*\n', text, re.M):
            cut.append((x.start(), x.end()))
    out, last = [], 0
    for a, b in sorted(cut):
        if a < last:
            continue
        out.append(text[last:a])
        last = b
    out.append(text[last:])
    t = ''.join(out)
    if re.search(r'\bg_0000000141(788AB8|F2E6B8|F2E780)\b', t):
        return text, []     # used outside the install helper: leave it
    t = re.sub(r'\b' + re.escape(helper) + r'\s*\(\s*\)', 'GetAllocator()', t)
    for old, new in ren.items():
        t = re.sub(r'(->|\.)(\s*)' + re.escape(old) + r'(\s*\()', r'\1\2' + new + r'\3', t)
    if itype != 'IAllocator':
        t = re.sub(r'\b' + re.escape(itype) + r'\b', 'IAllocator', t)
    if dtype != 'DefaultAllocator':
        t = re.sub(r'\b' + re.escape(dtype) + r'\b', 'DefaultAllocator', t)
    t = re.sub(r'\n{3,}', '\n\n', '#include "D2R/Allocator.h"\n' + t.lstrip('\n'))
    return t, pre + ['allocator classes (D2R/Allocator.h)']


def work(v):
    src = os.path.join(Q, 'matched', v, 'candidate.cpp')
    try:
        text0 = open(src, encoding='utf-8', errors='replace').read()
    except OSError:
        return v, None, None
    d = os.path.join(WORK, '_modernize', v)
    os.makedirs(d, exist_ok=True)
    path = os.path.join(d, 'candidate.cpp')
    text, did = text0, []
    if A.only in (None, 'alloc'):
        text, did = alloc(text)
    if A.only in (None, 'types'):
        text, d_ = types(text)
        did += d_
    if A.only in (None, 'stl'):
        text, d0 = stl(text)
        did += d0
    if A.only in (None, 'names'):
        text, d2 = names(path, text)
        did += d2
    if A.only in (None, 'protos'):
        text, d3 = protos(path, text)
        did += d3
    if not did or text == text0:
        return v, None, None
    open(path, 'w').write(text)
    import match
    try:
        r = match.run(va_key(v), path, IMG, log=False)
    except Exception as e:
        return v, 'ERROR', str(e)[:200]
    if r['status'] == 'INCONSISTENT':       # equal bytes; keep it if it settles something and disputes nothing new
        import consistency
        key = lambda p: sorted(re.sub(r'^.*?:\d+: ', '', x) for x in consistency.check(p, va_key(v)))
        shutil.copy(src, os.path.join(d, 'before.cpp'))
        old, new = key(os.path.join(d, 'before.cpp')), key(path)
        if len(new) < len(old) and len({x[:20] for x in new} - {x[:20] for x in old}) == 0:
            return v, 'EQUAL', did
    if r['status'] != 'EQUAL':
        return v, r['status'], (r.get('problems') or [''])[0][:200]
    return v, 'EQUAL', did


def apply(results, folder='_modernize'):
    """Move each EQUAL unit from work/<folder>/<VA>/ into the verified tree (each tool keeps its own folder, so two
    running at once never take each other's files)."""
    now = time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime())
    s = settings()
    for v, did in results:
        dst = os.path.join(Q, 'matched', v)
        new = open(os.path.join(WORK, folder, v, 'candidate.cpp')).read()
        if not os.path.exists(os.path.join(dst, 'candidate.cpp')) or open(os.path.join(dst, 'candidate.cpp')).read() == new:
            continue                                  # gone, or already applied (apply may run twice)
        res = json.load(open(os.path.join(dst, 'result.json')))
        n = len(res.get('reworks', [])) + 1
        shutil.copy(os.path.join(dst, 'candidate.cpp'), os.path.join(dst, 'previous%d.cpp' % n))
        open(os.path.join(dst, 'candidate.cpp'), 'w').write(new)
        res.setdefault('reworks', []).append(dict(contributor='modernize', chat=None, verified=now,
                                                  verifier=s.get('name'), what=did, replaced='previous%d.cpp' % n))
        json.dump(res, open(os.path.join(dst, 'result.json'), 'w'), indent=1)


ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('--limit', type=int, default=0)
ap.add_argument('--jobs', type=int, default=2)
ap.add_argument('--only', choices=('alloc', 'types', 'stl', 'names', 'protos'))
ap.add_argument('--units', help='a file of addresses: only these units')
ap.add_argument('--start', default='', help='only units at or after this VA (resume)')
ap.add_argument('--commit', action='store_true')
ap.add_argument('--batch', type=int, default=50, help='commit after this many changed units')
A = ap.parse_args()
IMG = Image(settings()['image'])

if __name__ == '__main__':
    todo = sorted(v for v in os.listdir(os.path.join(Q, 'matched')) if v >= A.start.upper().replace('0X', '').lstrip('0'))
    if A.units:
        only = {short(va_key(x)) for x in open(A.units).read().split()}
        todo = [v for v in todo if v in only]
    if A.limit:
        todo = todo[:A.limit]
    stats = {}
    kept, batch = [], []
    t0 = time.time()
    with Pool(A.jobs) as pool:
        for i, (v, st, info) in enumerate(pool.imap(work, todo, chunksize=4)):
            if st is None:
                continue
            stats[st] = stats.get(st, 0) + 1
            if st == 'EQUAL':
                batch.append((v, info))
            else:
                print('  kept as is: %s %s: %s' % (v, st, info), flush=True)
            if A.commit and len(batch) >= A.batch:
                b = list(batch)
                commit_and_push(['queue/matched'], 'modernize: %d verified sources to the current standard' % len(b),
                                lambda b=b: apply(b), tries=40)
                kept += b
                batch = []
            if i % 200 == 0:
                print('%d/%d  %.0fs  %s' % (i, len(todo), time.time() - t0, stats), flush=True)
    if batch:
        if A.commit:
            commit_and_push(['queue/matched'], 'modernize: %d verified sources to the current standard' % len(batch),
                            lambda: apply(batch), tries=40)
        kept += batch
    print('done: %s; %d changed%s' % (stats, len(kept), '' if A.commit else ' (not committed: --commit)'))
