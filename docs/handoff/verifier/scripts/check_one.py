# Recompile submitted candidates (from origin/main) like verify.py's check(), without touching the queue or git.
import os, sys, subprocess, shutil, tempfile
root = sys.argv[1]; sys.path.insert(0, os.path.join(root, 'tools')); os.chdir(root)
import headers
_main, _orig = headers.CACHE, headers.probe
def probe(src, tag='probe'):
    headers.CACHE = _main + '.c%d' % os.getpid(); return _orig(src, tag=tag + '_c%d' % os.getpid())
headers.probe = probe
from common import *
import match
img = Image(settings()['image'])
for v in sys.argv[2:]:
    t = tempfile.mkdtemp(dir='/home/claude/chk')
    p = os.path.join(t, 'candidate.cpp')
    lp = os.path.join(root, 'queue', os.environ.get('Q','submitted'), v, 'candidate.cpp')
    if os.environ.get('LOCAL') and os.path.exists(lp): shutil.copy(lp, p); r = match.run(va_key(v), p, img, log=False); print(v, r['status'], (r['problems'] or [''])[0][:200], flush=True); shutil.rmtree(t); continue
    open(p, 'w').write(subprocess.run(['git', 'show', 'origin/main:queue/%s/%s/candidate.cpp' % (os.environ.get('Q','submitted'), v) if False else 'origin/main:queue/' + os.environ.get('Q','submitted') + '/%s/candidate.cpp' % v], capture_output=True, text=True).stdout)
    r = match.run(va_key(v), p, img, log=False)
    print(v, r['status'], (r['problems'] or [''])[0][:200], flush=True)
    shutil.rmtree(t)
