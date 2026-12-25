# argscan.py : entries of the approved dropped-arguments table whose callee reads that register in its first straight run of code
import json,sys
sys.path.insert(0,'/root/s'); 
from vt import rd
from capstone import *
from capstone.x86 import *
md=Cs(CS_ARCH_X86,CS_MODE_64); md.detail=True
T=json.load(open('docs/handoff/verifier/state/approved_args.json'))
R=[{X86_REG_RCX,X86_REG_ECX,X86_REG_CX,X86_REG_CL},{X86_REG_RDX,X86_REG_EDX,X86_REG_DX,X86_REG_DL},{X86_REG_R8,X86_REG_R8D,X86_REG_R8W,X86_REG_R8B},{X86_REG_R9,X86_REG_R9D,X86_REG_R9W,X86_REG_R9B}]
n=0
for k,a in T.items():
    if not isinstance(a,list): continue
    va=int(k,16)
    try: code=rd(va,200)
    except Exception as e: print(k,'unreadable'); continue
    live={i for i in a if isinstance(i,int) and i<4}; bad=[]
    n+=1
    for ins in md.disasm(code,va):
        rr,rw=ins.regs_access()
        ops=[o for o in ins.operands]
        same=ins.mnemonic in('xor','sub') and len(ops)==2 and ops[0].type==X86_OP_REG and ops[1].type==X86_OP_REG and ops[0].reg==ops[1].reg
        for i in list(live):
            if set(rr)&R[i] and not same:
                bad.append((i,'%x %s %s'%(ins.address,ins.mnemonic,ins.op_str))); live.discard(i)
            elif set(rw)&R[i]: live.discard(i)
        if ins.mnemonic.startswith(('j','ret','call')) or not live: break
    for b in bad: print(k,b[0],b[1])
print(n,'entries')
