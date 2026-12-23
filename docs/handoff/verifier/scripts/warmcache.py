# Fill build/.member_probes.json (headers.probe's cache) for every verified unit, 4 processes, resumable. Records nothing in the repo.
import os, sys, json, time, multiprocessing
root = sys.argv[1]; N = int(sys.argv[2]) if len(sys.argv) > 2 else 4
sys.path.insert(0, os.path.join(root, 'tools')); os.chdir(root)
import headers, hashlib
M = headers.CACHE; md = os.path.join(root, 'queue', 'matched')
have = dict(headers._cache()); headers._CACHE_DATA = None
def work(k):
    headers.CACHE = '%s.w%d' % (M, k); headers._CACHE_DATA = None; n = 0; t = time.time()
    for d in vs[k::N]:
        try: src = open(os.path.join(md, d, 'candidate.cpp')).read()
        except OSError: continue
        if not [1 for n_, (kk, b) in headers.blocks(src).items() if kk in ('struct', 'union')]: continue
        if have.get(hashlib.sha256(src.encode()).hexdigest()) is not None: continue
        headers.probe(src, tag='warm%d' % k); n += 1
        if n % 500 == 0: headers._flush_cache(); print(k, n, '%.0fs' % (time.time() - t), flush=True)
    headers._flush_cache()
vs = sorted(d for d in os.listdir(md) if d != '.gitkeep')
ps = [multiprocessing.get_context('fork').Process(target=work, args=(k,)) for k in range(N)]
[p.start() for p in ps]; [p.join() for p in ps]
for k in range(N):
    p = '%s.w%d' % (M, k)
    if os.path.exists(p): have.update(json.load(open(p)))
json.dump(have, open(M + '.tmp', 'w')); os.replace(M + '.tmp', M)
print('done', len(have), 'entries,', sum(v is None for v in have.values()), 'did not compile', flush=True)
