"""argsites.py CALLEE : every call site, whether each reg / stack slot is written in the 40 instructions before the call, and the caller's state"""
import sys,struct,re; sys.path.insert(0,'/home/claude/iblis-2r/tools'); import common,capstone,os,bisect
from workqueue import *
os.chdir('/home/claude/iblis-2r')
pe=common.Image('/home/claude/image/d2r95032.pe'); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
F=common.functions(); st=queue_state(); K=sorted((int(k,16),v['size'],k) for k,v in F.items())
c=int(sys.argv[1],16); off=[0x20+8*i for i in range(int(sys.argv[2]) if len(sys.argv)>2 else 4)]
for a,sz,k in K:
    b=pe.read(a-0x140000000,sz)
    if not any(b[i] in(0xE8,0xE9) and a+i+5+struct.unpack_from('<i',b,i+1)[0]==c for i in range(len(b)-4)): continue
    L=list(md.disasm(b,a))
    for n,x in enumerate(L):
        if x.mnemonic in('call','jmp') and x.op_str=='0x%x'%c:
            w=set()
            for y in reversed(L[max(0,n-40):n]):
                if y.mnemonic=='call': break
                m=re.match(r'\w+ ptr \[rsp \+ (0x[0-9a-f]+)\],',y.op_str)
                if m: w.add(int(m[1],16))
                r=y.op_str.split(',')[0]
                for g,q in (('rcx','ecx'),('rdx','edx'),('r8','r8d'),('r9','r9d')):
                    if r in(g,q): w.add(g)
            print(k[-9:],sz,x.mnemonic,'%x'%(x.address-a),F[k]['state'],st.get(k,('open',))[0],sorted(str(z) if isinstance(z,str) else hex(z) for z in w if isinstance(z,str) or z in off))
