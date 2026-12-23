# sites.py VA...: every direct call or jump to VA from PCRE's code, and any 8-byte or rip-relative reference to it in the image's code around
import sys; sys.path[:0]=['/home/claude/iblis-2r/tools','/home/claude/l15']
from common import *
import idx,capstone,pickle,os
P='/tmp/calls.pkl'
if not os.path.exists(P):
    md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); C={}
    for k,v in functions().items():
        a=int(k,16)
        if 0x1412C4000<=a<0x14130AB70+0x400:
            for i in md.disasm(idx.rd(a,v['size']),a):
                if i.mnemonic in('call','jmp') and i.op_str.startswith('0x'): t=int(i.op_str,16)
                elif i.mnemonic=='lea' and 'rip' in i.op_str:
                    import re; m=re.search(r'rip ([+-]) (0x[0-9a-f]+)',i.op_str); t=i.address+i.size+(int(m[2],16) if m[1]=='+' else -int(m[2],16)) if m else 0
                else: continue
                if not a<=t<a+v['size'] or t==a: C.setdefault(t,[]).append((a,i.address,i.mnemonic))
    pickle.dump(C,open(P,'wb'))
C=pickle.load(open(P,'rb'))
for T in sys.argv[1:]: print(T,[('%X'%a,'%016X'%b,m) for a,b,m in C.get(int(T,16),[])])
