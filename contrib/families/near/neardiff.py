# neardiff.py VA TWIN : the instruction diff between two functions, addresses masked but real numbers kept
import os as _o,sys as _s;_D=_o.path.dirname(_o.path.abspath(__file__));_R=_o.path.abspath(_D+'/../../..');_s.path[:0]=[_D,_R+'/tools'];_o.makedirs(_R+'/work/_near',exist_ok=True)
import sys,re,difflib
0
from nport import dis,F
def body(va):
    out=[]; 
    for i in dis(va,F[va]):
        s=i.op_str
        if i.mnemonic[0]=='j' or i.mnemonic=='call': s=re.sub(r'^0x[0-9a-f]+$','T',s)
        s=re.sub(r'\[rip [+-] 0x[0-9a-f]+\]|\[rip\]','[G]',s); out.append(i.mnemonic+' '+s.replace('qword ptr ','q').replace('dword ptr ','d').replace('byte ptr ','b'))
    return out
v,t=int(sys.argv[1],16),int(sys.argv[2],16)
print('===%X from %X'%(v,t))
for l in list(difflib.unified_diff(body(t),body(v),'','',n=int(sys.argv[3]) if len(sys.argv)>3 else 1,lineterm=''))[2:]: print(l)
