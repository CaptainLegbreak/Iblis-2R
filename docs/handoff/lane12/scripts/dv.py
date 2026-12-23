# dv.py VA SIZE NAME files…: score whole-file variants against a larger extent
import sys,os,shutil,re,difflib; sys.path.insert(0,'/root')
C=os.getcwd()
from bt import *
import bt,capstone
from sd import *
va,n,nm=sys.argv[1:4]; n=int(n); a=int(va,16)
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
def nm_(t,i=0):
    t=re.sub(r'rip [+-] 0x\w+','rip',t); return re.sub(r'^(j\w+|call) (0x\w+|\+\w+).*',r'\1',t)
B=[nm_('%s %s'%(i.mnemonic,i.op_str)) for i in md.disasm(img.read(a-0x140000000,n),a)]
V=[];F={}
for f in sys.argv[4:]:
    f=os.path.join(C,f); q='/root/x/ft/probe/dv_%s_%s.cpp'%(va,os.path.basename(f).replace('.','_')); shutil.copy(f,q); V.append(q); F[q]=os.path.basename(f)
R=compile_units(V); out=[]
for q in V:
    try:
        A,l=bt.code(q[:-4]+'.obj',va,lambda s:nm in s); A=[nm_(t) for _,t in A]
        s=sum(max(j-i,y-x) for t,i,j,x,y in difflib.SequenceMatcher(None,A,B,autojunk=False).get_opcodes() if t!='equal'); out.append((s,l,F[q]))
    except Exception as e: out.append((9999,0,F[q]))
for x in sorted(out)[:int(os.environ.get('N','15'))]: print(*x)
