# side-by-side diff, addresses masked, only differing hunks. usage dd VA [ctx] [obj]
import sys,os,re,difflib
R='/home/claude/iblis-2r'; sys.path.insert(0,R+'/tools'); os.chdir(R)
from common import Obj, settings, markers, va_key, undecorate_base
import pgo, capstone, struct
v=sys.argv[1].lower().replace('0x',''); va=int(v,16); ctx=int(sys.argv[2]) if len(sys.argv)>2 else 3
objp=sys.argv[3] if len(sys.argv)>3 else 'work/%s/candidate.obj'%v.upper()
o=Obj(objp); src='work/%s/candidate.cpp'%v.upper()
defs,_=markers(src)
t=[k for k,x in defs.items() if va_key(x)==va_key('0x'+v)][0]
f=[s for s in o.functions() if undecorate_base(s['name'])==t] or [s for s in o.functions() if undecorate_base(s['name']).split('::')[-1]==t.split('::')[-1]]
f=f[0]
if not os.environ.get("RAW") and pgo.interesting(o,f):
    try:
        o2,n=pgo.normalise(o,f); o=o2; f=o.symbols[f['idx']]
    except Exception as e: print('pgo',e)
sec,a,b=o.extent(f)
nf=[x for x in o.functions() if x.get('sec',x.get('section'))==f.get('sec',f.get('section')) and not x['name'].startswith('$')]
if len(nf)<=1: b=len(sec['data'])
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
import json
fn=json.load(open('build/functions.json'))['functions']
size=next((x[1] for x in fn if int(x[0],16)==va),None)
d=open(settings()['image'],'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; op=struct.unpack_from('<H',d,pe+20)[0]
rva=va-0x140000000
for i in range(ns):
    so=pe+24+op+40*i; vs,vad,rs,rp=struct.unpack_from('<IIII',d,so+8)
    if vad<=rva<vad+vs: off=rp+rva-vad
def dis(data,base,rel):
    L=[]
    for i in md.disasm(data,0):
        s=i.op_str
        lab='%x'%i.address
        s=re.sub(r'\[rip[^\]]*\]','[rip@]',s)
        if i.mnemonic=='call' and s.startswith('0x'): s='@'
        L.append((i.address,i.mnemonic,s))
    idx={x[0]:n for n,x in enumerate(L)}
    out=[];
    for n,(ad,m,s) in enumerate(L):
        raw=s
        if m[0]=='j' and s.startswith('0x'):
            raw='@J'
        out.append((ad,m,s,m+' '+raw))
    return out
size=size or b-a
A=dis(sec['data'][a:b],0,1); B=dis(d[off:off+size],0,0)
print('ours %d bytes, original %d'%(b-a,size))
sm=difflib.SequenceMatcher(None,[x[3] for x in A],[x[3] for x in B],autojunk=False)
f=lambda x:'%04x %-7s %-36s'%x[:3] if x else ' '*49
for g in sm.get_grouped_opcodes(ctx):
    print('-'*60)
    for tag,i1,i2,j1,j2 in g:
        n=max(i2-i1,j2-j1)
        for k in range(n):
            x=A[i1+k] if i1+k<i2 else None; y=B[j1+k] if j1+k<j2 else None
            print((' ' if tag=='equal' else '*')+f(x)+'| '+f(y))
