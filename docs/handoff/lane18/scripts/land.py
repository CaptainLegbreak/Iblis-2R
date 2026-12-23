#!/usr/bin/env python3
"""land.py [VA...]: claim, minimise, tidy, settle names and submit each hit in pw/hits (default: all not yet landed)"""
import sys, os, re, subprocess, difflib, shutil, glob
A = sys.argv[1:]; sys.argv = ['land']
import perm; from perm import *
env = dict(os.environ, IBLIS_CHAT='2r-l18v'); env.pop('TMPDIR', None)
def run(*c, t=400): 
    r = subprocess.run(c, capture_output=True, text=True, env=env, timeout=t); return r.stdout + r.stderr
def ok(va, d, texts):
    ev = evaluate('0x%016X' % int(va, 16), d, [('x', t) for t in texts], 9e9)
    return {t: r['status'] for s, _, t, r in ev if s == 0}
def minimise(va, hit, base):
    d = PW + '/w/land' + va; os.makedirs(d, exist_ok=True); cur = hit
    for _ in range(8):
        a, b = base.split('\n'), cur.split('\n')
        ops = [o for o in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes() if o[0] != 'equal']
        c = ['\n'.join(b[:j1] + a[i1:i2] + b[j2:]) for t, i1, i2, j1, j2 in ops]
        if len(ops) < 2 or not c: break
        g = ok(va, d, c); c = [t for t in c if t in g]
        if not c: break
        cur = min(c, key=lambda t: sum(x[0] in '+-' for x in difflib.ndiff(a, t.split('\n'))))
    shutil.rmtree(d, True); return cur
def tidy(s):
    names = {}
    for m in re.finditer(r'\b(tArg|tVal)(\d+)\b', s):
        if m.group(0) not in names: names[m.group(0)] = 'tValue' + (str(len(names)) if names else '')
    for k, v in names.items(): s = re.sub(r'\b%s\b' % k, v, s)
    return s
def land(v):
    if any(os.path.exists('queue/%s/%s' % (q, v)) for q in ('matched', 'submitted')): print(v, 'already done'); shutil.move(PW + '/hits/%s.cpp' % v, PW + '/landed/'); return
    if not os.path.exists('queue/claimed/%s.json' % v) or '2r-l18v' not in open('queue/claimed/%s.json' % v).read():
        o = run('python3', 'tools/claim.py', '--chat', '2r-l18v', '--va', '0x' + v)
        if not re.search(r'^  0x0*%s ' % v, o, re.M): print(v, 'claim refused', o.strip()[-160:].replace('\n', ' ')); return
    hit = open(PW + '/hits/%s.cpp' % v).read(); os.makedirs('work/' + v, exist_ok=True)
    run('python3', 'tools/brief.py', '0x' + v)
    q = 'queue/attempted/%s/best.cpp' % v
    base = pretty(open(q, errors='replace').read()) if os.path.exists(q) else hit
    s = tidy(minimise(v, hit, base)); open('work/%s/candidate.cpp' % v, 'w').write(s)
    print('\n'.join(l for l in difflib.unified_diff(base.split('\n'), s.split('\n'), lineterm='', n=0) if l[0] in '+-')[:900])
    o = run('python3', 'tools/match.py', '0x' + v, '--scratch')
    if 'INCONSISTENT' in o:
        run('python3', 'contrib/families/near/confix.py', v, 'candidate', 'cf'); cf = 'work/%s/cf.cpp' % v
        if os.path.exists(cf): shutil.copy(cf, 'work/%s/candidate.cpp' % v)
        run('python3', '/home/claude/scripts/autofix.py', v); o = run('python3', 'tools/match.py', '0x' + v, '--scratch')
    for _ in range(6):
        m = re.search(r'(\w+)\+0x[0-9a-fA-F]+ is (\w+) in the verified tree \([^)]*\), not (\w+): use that name', o)
        if 'INCONSISTENT' not in o or not m: break
        c = open('work/%s/candidate.cpp' % v).read()
        if re.search(r'\b%s\b' % m.group(2), c): c = re.sub(r'\b%s\b' % m.group(1), '%s_%s' % (m.group(1), v), c)
        else: c = re.sub(r'\b%s\b' % m.group(3), m.group(2), c)
        open('work/%s/candidate.cpp' % v, 'w').write(c); o = run('python3', 'tools/match.py', '0x' + v, '--scratch')
    st = o.split('\n')[1] if '\n' in o else o
    if st != 'EQUAL': print(v, 'NEEDS HAND', '\n'.join(o.split('\n')[1:7])[:900]); return
    r = run('bash', '/home/claude/scripts/safesub.sh', v); print(r.strip()[-200:])
    if 'submitted' in r: shutil.move(PW + '/hits/%s.cpp' % v, PW + '/landed/%s.cpp' % v)
os.makedirs(PW + '/landed', exist_ok=True)
for v in A or [os.path.basename(f)[:-4] for f in sorted(glob.glob(PW + '/hits/*.cpp'))]:
    try: land(v)
    except Exception as e: print(v, 'CRASH', repr(e)[:300])
