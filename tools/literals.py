#!/usr/bin/env python3
"""Write string literals where a verified source names a string by its address.

  literals.py [--jobs N] [--limit N] [--commit]

`extern const char g_000000014171767C[];   // 0x000000014171767C` declares what was a literal in Blizzard's source. Where the
image has a NUL-terminated printable text in read-only data there, the declaration goes and every use becomes the text.
The compiler pools it like the original did, and match.py compares it at the address the code refers to. A unit is kept only
if it is still EQUAL (or disagrees with the tree no more than before); the replaced source stays as previous<n>.cpp."""
import argparse, json, os, re, shutil, struct, sys, time
from multiprocessing import Pool
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import consistency

DECL = re.compile(r'^[ \t]*(?:extern\s+)(?:"C"\s+)?(const\s+)?(?:unsigned\s+)?char\s+(?:const\s+)?(\w+)\s*\[\s*\w*\s*\]\s*;[ \t]*//\s*(0x[0-9A-Fa-f]{9,16})[^\n]*\n', re.M)
IMG = None


def text_at(img, va):
    """The literal at an address of the read-only data, as C++ source; None when there is no text."""
    rva = va - BASE
    if img.section(rva) != '.rdata':
        return None
    b = img.read(rva, 4096)
    n = b.find(b'\0')
    if n < 0 or img.read(rva - 1, 1) not in (b'\0', b'') and rva % 8:
        return None                                       # not the start of an object
    t = b[:n]
    if not all(32 <= c < 127 or c in (9, 10, 13) for c in t):
        return None
    if not n and any(b[1:4]):
        return None                                       # a zero byte of something else, not an empty text
    out = t.decode('ascii').replace('\\', '\\\\').replace('"', '\\"').replace('\n', '\\n').replace('\r', '\\r').replace('\t', '\\t')
    return '"' + out.replace('??', '?\\?') + '"'


def convert(text, img):
    did = []
    for m in list(DECL.finditer(text)):
        name, va = m.group(2), int(m.group(3), 16)
        lit = text_at(img, va)
        if lit is None:
            continue
        rest = text.replace(m.group(0), '', 1)
        code = re.sub(r'//[^\n]*', '', rest)
        # an array's own properties, or a write, are not a literal's
        if re.search(r'(sizeof\s*\(\s*|&\s*)%s\b|\b%s\s*\[[^\]]*\]\s*=[^=]|\bextern\b[^;]*\b%s\b' % (name, name, name), code):
            continue
        if not re.search(r'\b%s\b' % name, code):
            continue
        lines = []
        for l in rest.split('\n'):
            c, sep, note = l.partition('//') if '"' not in l.split('//')[0] else (l, '', '')
            cast = r'\((?:const char\s*\*|char const\s*\*)\)\s*'
            c = re.sub(cast + r'\(%s\)' % name, lambda _: lit, c)
            c = re.sub(cast + r'%s\b(?!\s*\[)' % name, lambda _: lit, c)
            c = re.sub(r'\b%s\b' % name, lambda _: lit, c)
            lines.append(c + sep + note)
        text = '\n'.join(lines)
        did.append(name)
    return text, did


def work(v):
    global IMG
    import match
    if IMG is None:
        IMG = Image(settings()['image'])
    src = os.path.join(Q, 'matched', v, 'candidate.cpp')
    text0 = open(src, encoding='utf-8', errors='replace').read()
    text, did = convert(text0, IMG)
    if not did:
        return v, 'NOTHING', ''
    d = os.path.join(WORK, '_literals', v)
    os.makedirs(d, exist_ok=True)
    path, old = os.path.join(d, 'candidate.cpp'), os.path.join(d, 'before.cpp')
    shutil.copy(src, old)
    open(path, 'w', encoding='utf-8').write(re.sub(r'\n{3,}', '\n\n', text).lstrip('\n'))
    try:
        r = match.run(va_key(v), path, IMG, log=False)
    except Exception as e:
        return v, 'ERROR', str(e)[:200]
    if r['status'] == 'INCONSISTENT' and len(consistency.check(path, va_key(v))) <= len(consistency.check(old, va_key(v))):
        return v, 'EQUAL', len(did)
    return v, r['status'], len(did) if r['status'] == 'EQUAL' else (r.get('problems') or [''])[0][:220]


def apply(vs):
    now = time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime())
    for v in vs:
        dst = os.path.join(Q, 'matched', v)
        cand = os.path.join(dst, 'candidate.cpp')
        new = open(os.path.join(WORK, '_literals', v, 'candidate.cpp'), encoding='utf-8').read()
        if not os.path.exists(cand) or open(cand, encoding='utf-8', errors='replace').read() == new:
            continue
        res = json.load(open(os.path.join(dst, 'result.json')))
        old = 'previous%d.cpp' % (len(res.get('reworks', [])) + 1)
        shutil.copy(cand, os.path.join(dst, old))
        open(cand, 'w', encoding='utf-8').write(new)
        res.setdefault('reworks', []).append(dict(contributor='literals', chat=None, verified=now, verifier=settings().get('name'),
                                                  what=['string literals'], replaced=old))
        json.dump(res, open(os.path.join(dst, 'result.json'), 'w'), indent=1)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--jobs', type=int, default=2)
    ap.add_argument('--limit', type=int, default=0)
    ap.add_argument('--batch', type=int, default=300)
    ap.add_argument('--commit', action='store_true')
    a = ap.parse_args()
    img = Image(settings()['image'])
    todo = []
    for v in sorted(os.listdir(os.path.join(Q, 'matched'))):
        p = os.path.join(Q, 'matched', v, 'candidate.cpp')
        if os.path.exists(p) and any(text_at(img, int(m.group(3), 16)) is not None
                                     for m in DECL.finditer(open(p, encoding='utf-8', errors='replace').read())):
            todo.append(v)
    print(len(todo), 'units name a text by its address', flush=True)
    if a.limit:
        todo = todo[::max(1, len(todo) // a.limit)][:a.limit]
    stats, batch, t0 = {}, [], time.time()

    def flush():
        if batch and a.commit:
            b = list(batch)
            commit_and_push(['queue/matched'], 'literals: %d verified sources write their texts as literals' % len(b), lambda: apply(b), tries=40)
        batch.clear()
    with Pool(a.jobs) as pool:
        for i, (v, st, info) in enumerate(pool.imap_unordered(work, todo, chunksize=4)):
            stats[st] = stats.get(st, 0) + 1
            if st == 'EQUAL':
                batch.append(v)
                if len(batch) >= a.batch:
                    flush()
            elif st != 'NOTHING':
                print('  kept as is: %s %s: %s' % (v, st, info), flush=True)
            if i % 200 == 199:
                print('%d/%d %.0fs %s' % (i + 1, len(todo), time.time() - t0, stats), flush=True)
    flush()
    print('done: %s' % stats)


if __name__ == '__main__':
    main()
