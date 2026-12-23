# slotflow.py CALLEE IDX : a register argument spilled to its home slot at entry: can the spilled value reach a read (or an lea) of the slot? Frame from the prologue's pushes and sub rsp; rbp/rax/r11 frame copies followed.
import sys, json; sys.path.insert(0,'/tmp/boardrepo/tools')
from common import *
import capstone
from capstone import x86
a=int(sys.argv[1],16); lo=8*(int(sys.argv[2])+1); hi=lo+8
img=Image(settings()['image']); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); md.detail=True
F={int(r[0],16):r[1] for r in json.load(open('/tmp/boardrepo/build/functions.json'))['functions']}
L=list(md.disasm(img.read(a-BASE,F[a]),a)); ix={i.address:k for k,i in enumerate(L)}; R=x86
FAM=(('rcx','ecx','cx','cl'),('rdx','edx','dx','dl'),('r8','r8d','r8w','r8b'),('r9','r9d','r9w','r9b'))[int(sys.argv[2])] if int(sys.argv[2])<4 else ()
seen=set(); st=[(0,0,())]; ACC=set(); bad=[]
while st:
    k,sp,fr=st.pop()
    while k<len(L) and (k,sp,fr) not in seen:
        seen.add((k,sp,fr)); i=L[k]; f=dict(fr); ops=i.operands; stop=False
        for n,o in enumerate(ops):
            if o.type==R.X86_OP_MEM and o.mem.index==0:
                b=i.reg_name(o.mem.base) if o.mem.base else ''
                base=sp if b=='rsp' else f.get(b)
                if base is None: continue
                p=base+o.mem.disp
                if p<hi and p+(1 if i.mnemonic=='lea' else o.size)>lo:
                    w=n==0 and i.mnemonic.startswith('mov'); own=w and len(ops)>1 and ops[1].type==R.X86_OP_REG and i.reg_name(ops[1].reg) in FAM and k<=8; ACC.add((i.address,i.mnemonic+' '+i.op_str))
                    if w and not own: stop=True
                    elif not w: bad.append('%x %s %s'%(i.address,i.mnemonic,i.op_str)); stop=True
        if stop: break
        m=i.mnemonic
        if m=='push': sp-=8
        elif m=='pop': sp+=8; f.pop(i.reg_name(ops[0].reg),None)
        elif m in('sub','add') and i.op_str.startswith('rsp,') and ops[1].type==R.X86_OP_IMM: sp+=ops[1].imm*(1 if m=='add' else -1)
        elif m=='mov' and ops[0].type==R.X86_OP_REG and ops[1].type==R.X86_OP_REG and i.reg_name(ops[1].reg)=='rsp': f[i.reg_name(ops[0].reg)]=sp
        elif m=='lea' and i.reg_name(ops[1].mem.base)=='rsp' and not ops[1].mem.index: f[i.reg_name(ops[0].reg)]=sp+ops[1].mem.disp
        elif ops and ops[0].type==R.X86_OP_REG and i.reg_name(ops[0].reg) in f and m not in('cmp','test'): f.pop(i.reg_name(ops[0].reg))
        if m=='call':
            for r in('rax','r11','rcx','rdx','r8','r9','r10'): f.pop(r,None)
        fr=tuple(sorted(f.items()))
        if m.startswith('j') and ops[0].type==R.X86_OP_IMM:
            t=ix.get(ops[0].imm)
            if m=='jmp':
                if t is None: break
                k=t; continue
            if t is not None: st.append((t,sp,fr))
        elif m in('ret','int3','jmp'): break
        k+=1
print('%X arg %s: slot accesses before an overwrite'%(a,sys.argv[2]), sorted('%x %s'%x for x in ACC)); print('  spilled value reaches a read:', sorted(set(bad)) or 'never', '| states', len(seen))
