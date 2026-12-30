# runlist.py ROOT OUT LISTFILE : LISTFILE has "VA<TAB>source path" lines; compile and compare each with ROOT's tools; OUT json {"VA|path": [status, first problems, functions_verified n]}
import sys, os, json, tempfile, shutil, multiprocessing, time
root, OUT, LST = sys.argv[1:4]; sys.path.insert(0, os.path.join(root, 'tools')); os.chdir(root)
from common import *
import match
img = Image(settings()['image'])
def one(l):
    va, p = l.split('\t'); t = tempfile.mkdtemp(dir='/home/claude/chk'); q = os.path.join(t, 'candidate.cpp'); shutil.copy(p, q)
    try: r = match.run(va_key(va), q, img, log=False); o = [r['status'], (r['problems'] or [''])[:2], [k for k in ('ltcg', 'pgo', 'homeslot', 'standin') if r.get(k)], any('moved_up' in x for x in r.get('ltcg') or [])]
    except BaseException as x: o = ['ERROR', repr(x)[:300], [], False]
    shutil.rmtree(t, ignore_errors=True); return l.replace('\t', '|'), o
L = [l for l in open(LST).read().split('\n') if l]; t0 = time.time(); D = {}
with multiprocessing.get_context('fork').Pool(int(os.environ.get('J', '4'))) as pool:
    for k, o in pool.imap_unordered(one, L, chunksize=4): D[k] = o
json.dump(D, open(OUT, 'w')); import collections
print(root, len(L), collections.Counter(o[0] for o in D.values()), 'moved_up', sum(bool(o[3]) for o in D.values()), '%.0fs' % (time.time() - t0))
