# Recompile already-verified functions from queue/matched (read only, nothing recorded) and compare the result with what was recorded.
import os, sys, json, shutil, tempfile, random, multiprocessing, time
root = sys.argv[1]; sys.path.insert(0, os.path.join(root, 'tools')); os.chdir(root)
import headers
_main, _orig = headers.CACHE, headers.probe
def probe(src, tag='probe'):
    headers.CACHE = _main + '.c%d' % os.getpid(); return _orig(src, tag=tag + '_c%d' % os.getpid())
headers.probe = probe
from common import *
import match
img = Image(settings()['image'])
def one(v):
    t = tempfile.mkdtemp(dir='/home/claude/chk'); p = os.path.join(t, 'candidate.cpp')
    shutil.copy(os.path.join(root, 'queue', 'matched', v, 'candidate.cpp'), p)
    try: r = match.run(va_key(v), p, img, log=False)
    except Exception as e: r = dict(status='EXC', problems=[repr(e)])
    shutil.rmtree(t, ignore_errors=True)
    old = json.load(open(os.path.join(root, 'queue', 'matched', v, 'result.json')))
    return v, r, old
if __name__ == '__main__':
    vs = sys.argv[2:]
    if vs[0].startswith('random:'):
        n = int(vs[0].split(':')[1]); al = sorted(x for x in os.listdir('queue/matched') if x != '.gitkeep'); random.seed(int(vs[0].split(':')[2])); vs = random.sample(al, n)
    t0 = time.time(); ok = 0; ST = []
    with multiprocessing.get_context('fork').Pool(4) as pool:
        for v, r, old in pool.imap_unordered(one, vs):
            same = r['status'] == 'EQUAL' and sorted(r['functions_verified']) == sorted(old.get('functions_verified', []))
            ok += same; ST.append(r["status"])
            lab = [k for k in ('ltcg', 'pgo', 'homeslot') if r.get(k)]
            if not same or lab: print(v, r['status'], 'same' if same else 'DIFFERS', lab, (r['problems'] or [''])[0][:160], flush=True)
    print('%d of %d reproduced as recorded, %.0f s' % (ok, len(vs), time.time() - t0))
    import collections; print(dict(collections.Counter(ST)))
