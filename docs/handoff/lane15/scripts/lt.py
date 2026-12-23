# lt.py VA src : compile, run the dropped-args strip of tools/ltcg.py, show ours (before/after) against the image
import where
import sys,os,difflib,re
sys.path.insert(0,os.environ.get('LT',where.REPO+'/tools')); os.chdir(where.REPO)
import idx, capstone
from importlib import util as _u
sys.path.insert(0,os.environ.get('LT',where.REPO+'/tools'))
import ltcg; print(ltcg.__file__)
from common import *
va=int(sys.argv[1],16); src=sys.argv[2]; f='/tmp/lt_%X'%va
import shutil; shutil.copy(src,f+'.cpp')
r=compile_unit(f+'.cpp',f+'.obj'); 
if not r[0]: print(str(r[1])[:1500]); sys.exit()
obj=Obj(f+'.obj'); defs,decl=markers(f+'.cpp')
def base(n): return undecorate_base(n).split('::')[-1]
nm=[a for a,v in defs.items() if v==va][0].split('::')[-1]
g=[s for s in obj.symbols.values() if s['type']==0x20 and s['sec']>0 and base(s['name'])==nm][0]
def mf(s):
    m=re.search(r'([0-9A-F]{16})',s['name']); 
    if m and m.group(1)[7]=='1' or m and m.group(1).startswith('0000000140') : return int(m.group(1),16)
    b=base(s['name'])
    for d in (defs,decl):
        for a,v in (d.items() if hasattr(d,'items') else []):
            if a.split('::')[-1]==b: return v
    return None
n=functions()[va_key(va)]['size']
drops=ltcg.table()
o2,recs=ltcg.strip(obj,g,mf,drops)
if o2 is None:
    print('strip: None'); 
    if '-f' not in sys.argv: o2=obj
print(len(recs),[ (r['at'],r['removed'],r.get('callee')) for r in recs])
g2=[s for s in o2.symbols.values() if s['name']==g['name']][0]
d=o2.sections[g2['sec']-1]['data'][g2['value']:]
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
def L(b,base,cnt=None):
    out=[]
    for i in md.disasm(b,base):
        out.append((i.address-base,i.size,i.mnemonic,i.op_str))
    return out
A=L(d,0); B=L(idx.rd(va,n),va)
def norm(x):
    if x[2][0]=='j': return x[2]
    if x[2]=='call' : return 'call'
    if x[2]=='nop': return 'nop'
    return x[2]+' '+re.sub(r'\[rip [+-] \w+\]|\[rip\]','G',x[3])
a=[norm(x) for x in A]; b=[norm(x) for x in B]
print('ours %d image %d'%(len(d),n))
for t,i,j,k,l in difflib.SequenceMatcher(None,a,b,autojunk=False).get_opcodes():
    if t=='equal':
        for x,y in zip(A[i:j],B[k:l]):
            if x[1]!=y[1]: print('size  ours +%x(%d) %s %s | image +%x(%d) %s'%(x+(y[0],y[1],y[2])))
    else:
        for x in A[i:j]: print(' - +%x(%d) %s %s'%x)
        for x in B[k:l]: print(' + +%x(%d) %s %s'%x)
