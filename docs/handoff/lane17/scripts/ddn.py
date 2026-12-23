"""dd.py <VA> <file.cpp> [ctx]: compile (project flags) and show an aligned diff against the image (after PGO normalisation)."""
import sys,os,re,difflib,shutil
R='/home/claude/iblis-2r'; sys.path.insert(0,R+'/tools')
VA=sys.argv[1].replace('0x','').upper().lstrip('0'); SRC=os.path.abspath(sys.argv[2]); CTX=int(sys.argv[3]) if len(sys.argv)>3 else 2
os.chdir(R)
from common import *
def ext_(O,s):
    """extent, but not stopped by the $LN labels of a jump table (2r-l17k)"""
    sec,x,y=O.extent(s)
    later=[t['value'] for t in O.symbols.values() if t['sec']==s['sec'] and t['value']>s['value'] and t['cls'] in (2,3,6) and not t['name'].startswith('$LN')]
    return sec,x,(min(later) if later else len(sec['data']))
import pgo,capstone
d='/tmp/dd_%s_%d'%(VA,os.getpid()); os.makedirs(d); f=d+'/v.cpp'; shutil.copy(SRC,f)
ob=compile_units([f]).get(f)
if not ob:
    print('COMPILE FAIL'); 
    import glob
    for l in glob.glob(d+'/*'): 
        if not l.endswith('.cpp'): print(open(l,errors='replace').read()[:3000])
    sys.exit(1)
O=Obj(ob); defs,_=markers(f)
t=os.environ.get('N') or [k for k,v in defs.items() if va_key(v)==va_key('0x'+VA)][0]
s=([x for x in O.functions() if undecorate_base(x['name'])==t]+[x for x in O.functions() if undecorate_base(x['name']).split('::')[-1]==t.split('::')[-1]])[0]
if pgo.interesting(O,s):
    O2,n=pgo.normalise(O,s)
    if O2 is not None: O=O2; s=O.symbols[s['idx']]
sec,x,y=ext_(O,s); code=sec['data'][x:y]
SZ=functions()[va_key('0x'+VA)]['size']; img=Image(settings()['image']).read(int(VA,16)-BASE,SZ)
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
rel={}
for r in sec.get('relocs',[]):
    try: rel[r['va']-x if 'va' in r else r['off']-x]=r
    except Exception: pass
def dis(c,ours):
    L=[];N=[]
    for i in md.disasm(c,0 if ours else int(VA,16)):
        raw='%-6s %s'%(i.mnemonic,i.op_str)
        s=i.mnemonic+' '+re.sub(r'rip( [+-] 0x[0-9a-f]+)?','rip',i.op_str)
        if i.mnemonic[0]=='j' or i.mnemonic=='call':
            if re.match(r'-?(0x|\d)',i.op_str):
                s=i.mnemonic; 
                if ours: raw='%-6s +%x'%(i.mnemonic,int(i.op_str,16)) if i.mnemonic!='call' else 'call   ?'
                else: raw='%-6s +%x'%(i.mnemonic,int(i.op_str,16)-int(VA,16)) if i.mnemonic!='call' else raw
        if i.mnemonic=='nop': s='nop'
        L.append(raw); N.append(s)
    return L,N
A,NA=dis(code,1); B,NB=dis(img,0)
print('ours %d B, orig %d B'%(len(code),SZ))
sm=difflib.SequenceMatcher(None,NA,NB,autojunk=False); bad=0
ops=sm.get_opcodes()
for q,(tg,i1,i2,j1,j2) in enumerate(ops):
    if tg=='equal':
        n=i2-i1; rng=range(n) if n<=2*CTX else list(range(CTX if q else 0))+[-1]+list(range(n-(CTX if q<len(ops)-1 else 0),n))
        for k in rng: print('   ...' if k<0 else '   %-50s | %s'%(A[i1+k],B[j1+k]))
    else:
        bad+=max(i2-i1,j2-j1)
        for k in range(max(i2-i1,j2-j1)): print(' * %-50s | %s'%(A[i1+k] if i1+k<i2 else '',B[j1+k] if j1+k<j2 else ''))
print('bad',bad)
shutil.rmtree(d)
