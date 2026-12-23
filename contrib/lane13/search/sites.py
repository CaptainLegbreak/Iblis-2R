# sites.py CALLEE:ARG ... : every call site, with the last write to the argument register before the call (back to the previous call)
import sys,os,struct,bisect
sys.path[:0]=['/home/claude/iblis-2r/tools','/home/claude/iblis-2r/contrib/families/near']; os.chdir('/home/claude/iblis-2r')
from img import rd
from common import functions
from capstone import *
F=sorted((int(k,16),v['size']) for k,v in functions().items()); A=[a for a,_ in F]
b=rd(0x140001000,0x15db000); md=Cs(CS_ARCH_X86,CS_MODE_64); md.detail=True
R=[{'rcx','ecx','cx','cl'},{'rdx','edx','dx','dl'},{'r8','r8d','r8w','r8b'},{'r9','r9d','r9w','r9b'}]
for q in sys.argv[1:]:
    c,n=q.split(':'); va=int(c,16); n=int(n); print(f'## 0x{va:X} arg {n}')
    tgt=va-0x140001000-5; S=[]
    for op in(0xe8,0xe9):
        i=b.find(bytes([op]))
        while i>=0:
            if i+5<=len(b) and struct.unpack_from('<i',b,i+1)[0]==tgt-i: S.append(0x140001000+i)
            i=b.find(bytes([op]),i+1)
    for s in S:
        k=bisect.bisect(A,s)-1; f,sz=F[k]; L=list(md.disasm(bytes(rd(f,s-f+5)),f))
        if not L or L[-1].address!=s: print(f'- 0x{s:X} in 0x{f:X}: not aligned'); continue
        w=None; stop='function start'
        for i in reversed(L[:-1]):
            if i.mnemonic=='call': stop=f'call at 0x{i.address:X}'; break
            _,wr=i.regs_access()
            if {i.reg_name(x) for x in wr}&R[n]: w=i; break
        print(f'- 0x{s:X} in 0x{f:X}: '+(f'WRITTEN by {w.mnemonic} {w.op_str} at 0x{w.address:X}' if w else f'not set since the {stop}'))
