# lint.py ROOT [--chat ID | VA ...] : compile submissions with warnings on and list the ones that point at source that can't be original (uninitialised reads, dead locals/code). Nothing recorded.
import os, sys, json, re, shutil, tempfile, multiprocessing, collections
root = sys.argv[1]; sys.path.insert(0, os.path.join(root, 'tools')); os.chdir(root)
from common import *
W = {'C4700': 'uninitialised local read', 'C4701': 'maybe uninitialised', 'C4703': 'maybe uninitialised pointer', 'C4189': 'local set, never used', 'C4101': 'unused local', 'C4702': 'unreachable code', 'C4552': 'statement without effect', 'C4553': 'statement without effect', 'C4715': 'path without a return', 'C4716': 'no return value', 'C4172': 'address of a local returned'}
def one(v):
    t = tempfile.mkdtemp(dir='/home/claude/chk'); p = os.path.join(t, 'candidate.cpp'); shutil.copy('queue/submitted/%s/candidate.cpp' % v, p)
    ok, out = compile_unit(p, os.path.join(t, 'o.obj'), ['/W4']); shutil.rmtree(t, ignore_errors=True)
    return v, ok, sorted({(m[0], m[2][:110], m[1]) for m in ((x.group(3), x.group(2), x.group(4)) for x in re.finditer(r'(candidate\.cpp)\((\d+)\).*?warning (C\d+): (.*)', out)) if m[0] in W})
if __name__ == '__main__':
    a = sys.argv[2:]
    vs = [f for f in sorted(os.listdir('queue/submitted')) if f != '.gitkeep']
    if a[:1] == ['--chat']: vs = [v for v in vs if json.load(open('queue/submitted/%s/result.json' % v)).get('chat') == a[1]]
    elif a: vs = a
    c = collections.Counter(); bad = 0
    with multiprocessing.get_context('fork').Pool(4) as p:
        for v, ok, w in p.imap_unordered(one, vs):
            for x in w: c[x[0]] += 1
            if w or not ok: print(v, '' if ok else 'NO COMPILE', w[:4], flush=True)
    print(len(vs), 'compiled;', dict(c))
