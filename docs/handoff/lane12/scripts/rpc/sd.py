# side by side: image dis of A vs B or obj
import sys; sys.path.insert(0,'/home/claude/iblis-2r/tools'); 
from common import *
import capstone,workqueue as w,difflib,re
img=Image(settings()['image']); F=w.functions(); md=capstone.Cs(3,8)
def dis(v,raw=False):
    va=int(v,16); s=F[va_key(v)]['size']
    out=[]
    for i in md.disasm(img.read(va-0x140000000,s),va):
        o=i.op_str
        if i.mnemonic[0]=='j' and o.startswith('0x'): o='+%x'%(int(o,16)-va)
        out.append((i.address-va,i.mnemonic+' '+o))
    return out
def show(a,b):
    A=dis(a) if isinstance(a,str) else a; B=dis(b) if isinstance(b,str) else b
    nz=lambda t: re.sub(r'\+[0-9a-f]+$','+',re.sub(r'rip [+-] 0x[0-9a-f]+','rip',re.sub('0x14[0-9a-f]{7}','C',re.sub(r' \{.*','',t))))
    sm=difflib.SequenceMatcher(None,[nz(x[1]) for x in A],[nz(x[1]) for x in B],autojunk=False)
    for t,i1,i2,j1,j2 in sm.get_opcodes():
        if t=='equal':
            print('   ... %d equal (+%x)'%(i2-i1,A[i1][0])); continue
        for k in range(max(i2-i1,j2-j1)):
            l=A[i1+k] if i1+k<i2 else None; r=B[j1+k] if j1+k<j2 else None
            print('%-60s | %s'%('+%x %s'%l if l else '','+%x %s'%r if r else ''))
if __name__=='__main__': show(sys.argv[1],sys.argv[2])
