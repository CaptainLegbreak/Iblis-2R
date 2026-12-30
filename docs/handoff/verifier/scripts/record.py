# record.py ROOT PASSFILE BACKJSON [--headers] : record the passed submissions and send the others back through tools/verify.py, with the results review.py found.
# PASSFILE: VAs, one per word. BACKJSON: {VA: reason}. A submission whose source changed since review.py compiled it is left alone.
import sys, os, json, hashlib, runpy
root = sys.argv[1]; tools = os.path.join(root, 'tools'); sys.path.insert(0, tools); os.chdir(root)
from common import *
import match, common
J = json.load(open('/home/claude/judged.json')); PASS = open(sys.argv[2]).read().split() if sys.argv[2] != '-' else []; BACK = json.load(open(sys.argv[3])) if sys.argv[3] != '-' else {}
sub = os.path.join(root, 'queue', 'submitted')
def sha(e): return hashlib.sha256(open(os.path.join(sub, e, 'candidate.cpp'), 'rb').read()).hexdigest()
cache, keep = {}, set()
for e in PASS + list(BACK):
    if e in keep or not os.path.isdir(os.path.join(sub, e)): print('not waiting (or named twice):', e); continue
    if J[e]['sha'] != sha(e): print('source changed since the review, left alone:', e); continue
    r = J[e]['r']
    if e in BACK: r = dict(r, status='NOT_ACCEPTED', problems=[BACK[e]])
    elif r['status'] != 'EQUAL': print('not equal, left alone:', e); continue
    cache[va_key(e)] = r; keep.add(e)
if not keep: sys.exit('nothing to record')
_ld = os.listdir
os.listdir = lambda p='.': [x for x in _ld(p) if x in keep] if os.path.abspath(p) == os.path.abspath(sub) else _ld(p)
match.run_verifier = lambda va, src, img: cache[va_key(va)]
_cap = common.commit_and_push
def commit_and_push(paths, message, apply, tries=12):
    def guarded():
        res = apply.__globals__['results']
        for e in list(keep):
            if va_key(e) in res and os.path.isdir(os.path.join(sub, e)) and sha(e) != J[e]['sha']: del res[va_key(e)]; print('source replaced meanwhile, left alone:', e)
        return apply()
    return _cap(paths, message, guarded, tries)
common.commit_and_push = commit_and_push
sys.argv = [os.path.join(tools, 'verify.py')] + ([] if '--headers' in sys.argv else ['--skip-headers']) + ['--jobs', '1']
runpy.run_path(sys.argv[0], run_name='__main__')
