import sys,os,re,struct,difflib,json
R=os.environ.get('SDR',__import__('os').path.abspath(__file__).rsplit('/contrib/',1)[0]+''); sys.path.insert(0,R+'/tools'); os.chdir(R)
from common import *
import pgo, capstone
va=int(sys.argv[1],16); ctx=int(sys.argv[2]) if len(sys.argv)>2 else 2
wd=R+'/work/%X/'%va
o=Obj(wd+'candidate.obj')
defs,_=markers(wd+'candidate.cpp')
t=[k for k,v in defs.items() if va_key(v)==va_key(hex(va))][0]
f=[s for s in o.functions() if undecorate_base(s['name'])==t] or [s for s in o.functions() if undecorate_base(s['name']).split('::')[-1]==t.split('::')[-1]]
f=f[0]
if pgo.interesting(o,f):
    try:
        o2,n=pgo.normalise(o,f); o=o2; f=o.symbols[f['idx']]
    except Exception as e: print('pgo',e)
sec,a,b=o.extent(f)
if bytes(sec['data'][b-2:b]) in (b'\xff\xe0',b'\xff\xe1',b'\xff\xe2'): b=len(sec['data'])
rel={r['va']-a if isinstance(r,dict) else r[0]-a:r for r in sec.get('relocs',[]) } if isinstance(sec,dict) else {}
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
def norm(code,base):
    L=list(md.disasm(code,base)); out=[]
    for i in L:
        s=i.op_str
        if i.mnemonic[0]=='j' and s.startswith('0x'):
            s='+%d'%0 if 0 else 'L'
        elif i.mnemonic=='call' and s.startswith('0x'): s='F'
        s=re.sub(r'\[rip( [+-] 0x[0-9a-f]+)?\]','[G]',s)
        out.append((i.address-base,(i.mnemonic+' '+s)))
    return out
ours=norm(sec['data'][a:b],0)
d=open(settings()['image'],'rb').read()
fn=json.load(open('build/functions.json')); fl=fn['functions'] if isinstance(fn,dict) else fn
size=None
for e in fl:
    if int(e[0],16)==va: size=e[1]
pe=struct.unpack_from('<I',d,0x3c)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; op=struct.unpack_from('<H',d,pe+20)[0]; rva=va-0x140000000
for i in range(ns):
    vs,vaddr,rs,rp=struct.unpack_from('<IIII',d,pe+24+op+40*i+8)
    if vaddr<=rva<vaddr+vs: off=rp+rva-vaddr
orig=norm(d[off:off+size],0)
x=[t for _,t in orig]; y=[t for _,t in ours]
if os.environ.get('RAW'):
    print('\n'.join('%x %s'%t for t in ours)); sys.exit()
print('orig %d ours %d'%(size,b-a))
sm=difflib.SequenceMatcher(None,x,y,autojunk=False)
last=0
for tag,i1,i2,j1,j2 in sm.get_opcodes():
    if tag=='equal':
        n=i2-i1
        if n<=2*ctx: 
            for k in range(n): print('   %4x %4x  %s'%(orig[i1+k][0],ours[j1+k][0],x[i1+k]))
        else:
            for k in range(ctx if i1 else 0): print('   %4x %4x  %s'%(orig[i1+k][0],ours[j1+k][0],x[i1+k]))
            print('   ...')
            if i2<len(x) or j2<len(y):
                for k in range(n-ctx,n): print('   %4x %4x  %s'%(orig[i1+k][0],ours[j1+k][0],x[i1+k]))
    else:
        for k in range(i1,i2): print(' - %4x       %s'%(orig[k][0],x[k]))
        for k in range(j1,j2): print(' +      %4x  %s'%(ours[k][0],y[k]))
