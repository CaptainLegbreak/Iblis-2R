#!/usr/bin/env python3
"""mt.py try VA [f.cpp...]   compile variants in one go, judge each (never logged); default work/VA/v/*.cpp
mt.py diff VA [f.cpp] [ctx]  masked diff of ours vs the image (default candidate.cpp)
mt.py dis VA [f.cpp]         our disassembly"""
import sys, os, glob, re, difflib, struct
os.chdir('/home/claude/iblis-2r'); sys.path.insert(0, 'tools')
import common, match, capstone
from common import *
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
_img = None
def img():
    global _img
    if _img is None: _img = Image(settings()['image'])
    return _img
FN = None
def size(va):
    global FN
    if FN is None: FN = functions()
    return FN[va_key(va)]['size']
def norm(ins, relocs=None, base=0):
    out = []
    for i in ins:
        s = i.op_str
        if i.mnemonic[0] == 'j':
            if s.startswith('0x'):
                t = int(s, 16) - base; s = 'T'
        elif i.mnemonic == 'call' and s.startswith('0x'): s = 'T'
        s = re.sub(r'rip( [-+] 0x[0-9a-f]+)?', 'G', s)
        s = re.sub(r'0x1[45][0-9a-f]{7}\b', 'A', s)
        s = s.replace('qword ptr ', 'q').replace('dword ptr ', 'd').replace('xmmword ptr ', 'x').replace('byte ptr ', 'b').replace('word ptr ', 'w')
        out.append(i.mnemonic + ' ' + s)
    return out
def ours(src):
    o = Obj(os.path.splitext(src)[0] + '.obj'); return o
def target_sym(o, src, va):
    defs, _ = markers(src)
    t = [k for k, v in defs.items() if va_key(v) == va_key(va)][0]
    if t.startswith('thunk:vdtor'):
        sp = t.split(':', 2)[2]; p = '??_G' + (sp if sp.startswith('?') else '@'.join(reversed(sp.split('::')))) + '@@'
        f = [s for s in o.functions() if s['name'].startswith(p)]
    else:
        f = [s for s in o.functions() if undecorate_base(s['name']) == t] or [s for s in o.functions() if undecorate_base(s['name']).split('::')[-1] == t.split('::')[-1]]
    return f[0] if f else None
def ourdis(src, va, pg=True):
    o = ours(src); f = target_sym(o, src, va)
    if f is None: return None
    try:
        import pgo
        if pg and pgo.interesting(o, f):
            o2, _ = pgo.normalise(o, f)
            if o2 is not None: o = o2; f = o.symbols[f['idx']]
    except Exception: pass
    sec, a, b = o.extent(f)
    if len(sec['data']) - a > b - a and b - a < size(va) - 15: b = min(len(sec['data']), a + size(va) + 200)   # jump-table labels cut the extent short
    return list(md.disasm(sec['data'][a:b], 0))
def imgdis(va):
    v = int(va, 16); return list(md.disasm(img().read(v - BASE, size(va)), v))
def score(src, va):
    d = ourdis(src, va)
    if d is None: return 9999
    a = norm(imgdis(va), base=int(va, 16)); b = norm(d)
    return sum(1 for l in difflib.ndiff(a, b) if l[0] in '+-')
def judge(srcs, va):
    done = compile_units(srcs)
    save = match.compile_unit
    res = {}
    for s in srcs:
        if not done[s]:
            match.compile_unit = save; r = match.run_build(va, s, img(), False, 'unit'); res[s] = (r, 9999); continue
        data = open(done[s], 'rb').read()
        def fake(src, out, extra=(), data=data):
            open(out, 'wb').write(data); return True, ''
        match.compile_unit = fake
        try: r = match.run_build(va, s, img(), False, 'unit')
        except Exception as e: r = dict(status='CRASH', problems=[repr(e)[:200]])
        finally: match.compile_unit = save
        try: sc = 0 if r['status'] in ('EQUAL', 'INCONSISTENT') else score(s, va)
        except Exception as e: sc = 8888
        res[s] = (r, sc)
    return res
def main():
    cmd, va = sys.argv[1], '0x%016X' % int(sys.argv[2], 16); d = 'work/%X' % int(va, 16)
    if cmd == 'try':
        fs = sys.argv[3:] or sorted(glob.glob(d + '/v/*.cpp'))
        fs = [f if os.path.exists(f) else d + '/' + f for f in fs]
        for s, (r, sc) in judge(fs, va).items():
            print('%-28s %-13s %5d  %s' % (os.path.basename(s), r['status'], sc, (' | '.join(p.strip() for p in r['problems'][:4] if 'bodies not compared' not in p))[:int(os.environ.get('W','230'))]))
    else:
        f = sys.argv[3] if len(sys.argv) > 3 else 'candidate.cpp'
        if not os.path.exists(f): f = d + '/' + f
        if not os.path.exists(f): print('no file', f); return
        o = os.path.splitext(f)[0] + '.obj'
        if not os.path.exists(o) or os.path.getmtime(o) < os.path.getmtime(f):
            ok, out = compile_unit(f, o)
            if not ok: print(out[-3000:]); return
        if cmd == 'dis':
            for i in ourdis(f, va): print('%4x %s %s' % (i.address, i.mnemonic, i.op_str))
            return
        ctx = int(sys.argv[4]) if len(sys.argv) > 4 else 2
        a = norm(imgdis(va), base=int(va, 16)); b = norm(ourdis(f, va))
        print('\n'.join(l for l in difflib.unified_diff(a, b, 'image', 'ours', lineterm='', n=ctx)))
if __name__ == '__main__': main()
