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
  types  structs renamed to the name their type cluster takes (build/type_unify.json, tools/typeunify.py)
  protos declarations whose prototype the tree has since settled take the tree's declaration (from build/registry.json,
         with a forward declaration of each struct it names that the unit lacks).
A changed unit is recompiled by match.py's judge: it is kept only if it is still EQUAL (the same bytes) and agrees
with the verified tree; otherwise the verified source stays as it is. A kept change replaces candidate.cpp, keeps the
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
        if n and n.group(1) != m.group(3).split('::')[-1]:
            renames[n.group(1)] = m.group(3).split('::')[-1]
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
    if A.only in (None, 'types'):
        text, did = types(text)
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
    if r['status'] != 'EQUAL':
        return v, r['status'], (r.get('problems') or [''])[0][:200]
    return v, 'EQUAL', did


def apply(results):
    now = time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime())
    s = settings()
    for v, did in results:
        dst = os.path.join(Q, 'matched', v)
        new = open(os.path.join(WORK, '_modernize', v, 'candidate.cpp')).read()
        if not os.path.exists(os.path.join(dst, 'candidate.cpp')) or open(os.path.join(dst, 'candidate.cpp')).read() == new:
            continue                                  # gone, or already applied (apply may run twice)
        res = json.load(open(os.path.join(dst, 'result.json')))
        n = len(res.get('reworks', [])) + 1
        shutil.copy(os.path.join(dst, 'candidate.cpp'), os.path.join(dst, 'previous%d.cpp' % n))
        shutil.copy(os.path.join(WORK, '_modernize', v, 'candidate.cpp'), os.path.join(dst, 'candidate.cpp'))
        res.setdefault('reworks', []).append(dict(contributor='modernize', chat=None, verified=now,
                                                  verifier=s.get('name'), what=did, replaced='previous%d.cpp' % n))
        json.dump(res, open(os.path.join(dst, 'result.json'), 'w'), indent=1)


ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('--limit', type=int, default=0)
ap.add_argument('--jobs', type=int, default=2)
ap.add_argument('--only', choices=('types', 'stl', 'names', 'protos'))
ap.add_argument('--start', default='', help='only units at or after this VA (resume)')
ap.add_argument('--commit', action='store_true')
A = ap.parse_args()
IMG = Image(settings()['image'])

if __name__ == '__main__':
    todo = sorted(v for v in os.listdir(os.path.join(Q, 'matched')) if v >= A.start.upper().replace('0X', '').lstrip('0'))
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
            if A.commit and len(batch) >= 200:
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
