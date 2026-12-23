#!/usr/bin/env python3
"""land2.py [--once]: batches of up to 7 from pw/hits: claim, minimise, settle names, check twice, submit together, release the rest"""
import sys, os, re, subprocess, difflib, shutil, glob, json, time
once = '--once' in sys.argv; sys.argv = ['land2']
import perm; from perm import *
from importlib import util
src = open('/home/claude/scripts/land.py').read().split('def land(v):')[0].split("import perm; from perm import *")[1]; exec(src)
CH = '2r-l18v'; H = PW + '/hits/'
for x in ('landed', 'hand', 'skipped'): os.makedirs(PW + '/' + x, exist_ok=True)
def log(*a):
    s = time.strftime('%H:%M:%S ') + ' '.join(str(x) for x in a); print(s, flush=True); open(PW + '/land.log', 'a').write(s + '\n')
def scratch(v): return run('python3', 'tools/match.py', '0x' + v, '--scratch')
def prepare(v):
    hit = open(H + v + '.cpp').read(); os.makedirs('work/' + v, exist_ok=True); C = 'work/%s/candidate.cpp' % v
    pass
    q = 'queue/attempted/%s/best.cpp' % v
    s = hit
    if '//keep' in hit: s = hit.replace('//keep\n', '')
    elif os.path.exists(q): s = tidy(minimise(v, hit, pretty(open(q, errors='replace').read())))
    open(C, 'w').write(s); o = scratch(v)
    if 'INCONSISTENT' in o:
        run('python3', 'contrib/families/near/confix.py', v, 'candidate', 'cf'); cf = 'work/%s/cf.cpp' % v
        if os.path.exists(cf): shutil.copy(cf, C)
        run('python3', '/home/claude/scripts/autofix.py', v); o = scratch(v)
    for _ in range(8):
        m = re.search(r'(\w+)\+0x[0-9a-fA-F]+ is (\w+) in the verified tree \([^)]*\), not (\w+): use that name', o)
        if 'INCONSISTENT' not in o or not m: break
        c = open(C).read()
        if re.search(r'\b%s\b' % m.group(2), c) or not re.search(r'[0-9A-F]{8}|Strc', m.group(1)): c = re.sub(r'\b%s\b' % m.group(1), '%s_%s' % (m.group(1), v), c)
        else: c = re.sub(r'\b%s\b' % m.group(3), m.group(2), c)
        open(C, 'w').write(c); o = scratch(v)
    if os.path.exists(q): open(PW + '/diffs/' + v + '.txt', 'w').write('\n'.join(l for l in difflib.unified_diff(pretty(open(q, errors='replace').read()).split('\n'), pretty(open(C).read()).split('\n'), lineterm='', n=1)))
    st = o.split('\n')[1] if '\n' in o else o
    if st != 'EQUAL': return '\n'.join(l for l in o.split('\n')[1:9] if 'bodies not' not in l)[:1200]
    if '__restrict' in open(C).read() and not (os.path.exists(q) and '__restrict' in open(q, errors='replace').read()): return 'needs __restrict, which the image does not show'
    w = warns(C); w0 = warns(q) if os.path.exists(q) else []
    if len(w) > len(w0): return 'new compiler warnings: %s (before: %s)' % (w, w0)
    r = ok(v, PW + '/w/chk' + v, [open(C).read()]) if os.makedirs(PW + '/w/chk' + v, exist_ok=True) is None else {}
    shutil.rmtree(PW + '/w/chk' + v, True)
    if list(r.values()) != ['EQUAL']: return 'not equal without the proved-args table: %s' % list(r.values())
    return None
def logged(v):
    o = run('python3', 'tools/match.py', '0x' + v); j = json.load(open('work/%s/last_compare.json' % v))
    if j.get('status') != 'EQUAL' or j.get('build') != 'unit' or re.search(r"compiled as retail was|temporaries' flag", o): return 'logged run: %s %s' % (j.get('status'), j.get('build'))
    return None
WARN = re.compile(r'warning (C4101|C4189|C4700|C4701|C4703|C4702)')
def warns(p):
    code, o = common.run_cl([p], '/tmp/w_land.obj', ['/W4'] + common.unit_flags(p)); return sorted(WARN.findall(o))
def busy(v): return any(os.path.exists('queue/%s/%s' % (q, v)) for q in ('matched', 'submitted'))
F = common.functions()
while True:
    run('git', 'pull', '-q')
    L = []
    for f in sorted(glob.glob(H + '*.cpp'), key=os.path.getmtime):
        v = os.path.basename(f)[:-4]
        if busy(v) or os.path.exists('queue/claimed/%s.json' % v) and CH not in open('queue/claimed/%s.json' % v).read() or F.get(va_key('0x' + v), {}).get('state') in ('middleware', 'protected', 'missing'): shutil.move(f, PW + '/skipped/'  + v + '.cpp'); log(v, 'skipped: done, claimed elsewhere or not a target'); continue
        L.append(v)
    mine = re.findall(r'^  0x0*([0-9A-F]+) +\d+ B ', run('python3', 'tools/claim.py', '--mine', '--chat', CH), re.M)
    if not mine and L:
        # settle everything before claiming, so that nothing is claimed only to be given back (each give-back is a push)
        for v in list(L[:9]):
            try: e = prepare(v)
            except Exception as x: e = 'CRASH ' + repr(x)[:300]
            if e: shutil.copy('work/%s/candidate.cpp' % v, PW + '/hand/%s.cpp' % v); os.remove(H + v + '.cpp'); L.remove(v); log(v, 'HAND', e)
        if not L:
            if once: break
            continue
        open('/tmp/land.txt', 'w').write('\n'.join('0x%016X' % int(v, 16) for v in L[:7]) + '\n')
        o = run('python3', 'tools/claim.py', '--chat', CH, '--list', '/tmp/land.txt', '--no-skip')
        mine = re.findall(r'^  0x0*([0-9A-F]+) +\d+ B ', o, re.M)
        if not mine: log('claim gave nothing', o[-300:])
        for v in L[:7]:
            if v not in mine: shutil.move(H + v + '.cpp', PW + '/skipped/' + v + '.cpp'); log(v, 'not claimable')
    good, bad = [], {}
    for v in mine:
        if not os.path.exists(H + v + '.cpp'): bad[v] = None; continue
        try: e = prepare(v) or logged(v)
        except Exception as x: e = 'CRASH ' + repr(x)[:300]
        if e: bad[v] = e; shutil.copy('work/%s/candidate.cpp' % v, PW + '/hand/%s.cpp' % v); log(v, 'HAND', e)
        else: good.append(v)
    if good:
        for _ in range(8):
            o = run('python3', 'tools/submit.py', *['0x' + v for v in good])
            if any(re.search(r'submitted 0x0*%s\b' % v, o) or busy(v) for v in good): break
            log('submit try failed', o[-200:]); time.sleep(20)
        for v in good:
            if re.search(r'submitted 0x0*%s\b' % v, o) or busy(v): shutil.move(H + v + '.cpp', PW + '/landed/%s.cpp' % v); log(v, 'SUBMITTED')
            elif re.search(r'refus|not allowed|differs|unreviewed', o): bad[v] = 'submit: ' + o[-300:]; log(v, bad[v])
            else: log(v, 'submit undecided, kept for next round', o[-200:])
    for v, e in bad.items():
        if os.path.exists(H + v + '.cpp'): os.remove(H + v + '.cpp')
        if e is None and os.path.exists(PW + '/relnote/' + v): r = run('python3', 'tools/release.py', '0x' + v, open(PW + '/relnote/' + v).read().strip())
        elif e is None: r = run('python3', 'tools/release.py', '0x' + v, '--untried', 'claimed without a draft')
        else: r = run('python3', 'tools/release.py', '0x' + v, 'byte-equal or close, needs settling: ' + e.replace('\n', ' ')[:300])
        if os.path.exists('queue/claimed/%s.json' % v): log(v, 'release?', r[-200:])
    if once or os.path.exists(PW + '/STOPLAND'): break
    if not L: time.sleep(20)
