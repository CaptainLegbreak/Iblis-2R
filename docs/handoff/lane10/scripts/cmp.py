#!/usr/bin/env python3
# cmp.py VA [full]: aligned diff of our candidate.obj against the image (local analysis only)
import sys,os,re,difflib
R=[a[5:] for a in sys.argv if a.startswith('root=')]; sys.argv=[a for a in sys.argv if not a.startswith('root=')]; os.chdir(R[0] if R else '/home/claude/iblis-2r'); sys.path.insert(0,'tools'); sys.path.insert(0,'/home/claude/s')
from common import Obj,markers,va_key,undecorate_base
import pgo,capstone,json
from q import D,off
va=int(sys.argv[1],16); w='work/%X/'%va
o=Obj(w+'candidate.obj'); defs,_=markers(w+'candidate.cpp')
t=[k for k,v in defs.items() if va_key(v)==va_key('0x%016X'%va)][0]
f=[s for s in o.functions() if undecorate_base(s['name'])==t] or [s for s in o.functions() if undecorate_base(s['name']).split('::')[-1]==t.split('::')[-1]]
f=f[0]
try:
    if pgo.interesting(o,f):
        o,_n=pgo.normalise(o,f); f=o.symbols[f['idx']]
except Exception as e: print('pgo:',e)
sec,a,b=o.extent(f)
if not sec.get('name','').startswith('.text$x'): b=max(b,len(sec['data'])) if a==0 else b
F={int(x,16):n for x,n,*_ in json.load(open('build/functions.json'))['functions']}
n=F.get(va,b-a)
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
def dis(code,base):
    L=[(i.address-base,i.mnemonic,i.op_str,i.size) for i in md.disasm(code,base)]
    return L
A=dis(bytes(sec['data'][a:b]),0); B=dis(D[off(va):off(va)+n],va)
def key(L,base):
    out=[]
    for ad,m,s,z in L:
        if m=='call' and s.startswith('0x') or m=='call' and s.isdigit(): s='T'
        elif m.startswith('j'): s='L'
        elif 'rip' in s: s=re.sub(r'rip( [-+] 0x[0-9a-f]+| [-+] \d+)?','rip+D',s)
        out.append(m+' '+s)
    return out
ka,kb=key(A,0),key(B,va)
sm=difflib.SequenceMatcher(None,ka,kb,autojunk=False)
print('ours %d bytes, original %d; %d vs %d insns, %d equal'%(b-a,n,len(ka),len(kb),sum(x.size for x in sm.get_matching_blocks())))
full=len(sys.argv)>2
def tx(L,i,va0):
    ad,m,s,z=L[i]
    if m.startswith('j') and s.startswith('0x'): s='+%x'%(int(s,16)-va0)
    return '%04x %-6s %s'%(ad,m,s)
cx=3
try:
  pass
except Exception: pass
import signal; signal.signal(signal.SIGPIPE,signal.SIG_DFL)
for tag,i1,i2,j1,j2 in sm.get_opcodes():
    if tag=='equal':
        r=list(range(i2-i1))
        if not full and len(r)>2*cx: r=r[:cx]+[None]+r[-cx:]
        for k in r:
            if k is None: print('   ...'); continue
            print('   %-52s | %s'%(tx(A,i1+k,0),tx(B,j1+k,va)))
    else:
        for k in range(max(i2-i1,j2-j1)):
            l=tx(A,i1+k,0) if i1+k<i2 else ''; r=tx(B,j1+k,va) if j1+k<j2 else ''
            print(' * %-52s | %s'%(l,r))
