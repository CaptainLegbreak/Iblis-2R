# sitearg.py VA:idx ... : what each direct call of VA passes as argument idx (from argcheck's stack heights); if a frame address, every other place in the caller that touches that slot
import sys
items=sys.argv[1:]; sys.argv=['x']
src=open('/home/claude/scripts/argcheck.py').read()
i=src.index('\ndef ',src.index('def load(v)')); exec(src[:i])
ARGN=['rcx','rdx','r8','r9']
def slot(f,k,op):
    if op.type!=X86_OP_MEM or not op.mem.base or op.mem.index: return None
    b=f.ins[k].reg_name(op.mem.base)
    if f.sp[k] is None: return None
    if b=='rsp': return f.sp[k]+op.mem.disp
    if b in f.al[k]: return f.al[k][b]+op.mem.disp
for it in items:
    v,x=it.split(':'); v=int(v,16)
    for ix in map(int,x.split(',')):
        for (caller,site,op) in CALLS.get(v,[]):
            f=load(caller); k=f.at[site]; val=None; how=''
            if ix<4:
                val=f.al[k].get(ARGN[ix])
                if val is None:
                    for j in range(k-1,max(-1,k-60),-1):
                        _,w=f.ins[j].regs_access()
                        if ARGN[ix] in {FAM.get(f.ins[j].reg_name(r)) for r in w}: how='%x %s %s'%(f.ins[j].address,f.ins[j].mnemonic,f.ins[j].op_str); break
            else:
                want=f.sp[k]+8*ix
                for j in range(k-1,max(-1,k-60),-1):
                    o=f.ins[j].operands
                    if o and slot(f,j,o[0])==want and f.ins[j].mnemonic.startswith('mov'):
                        rn=f.ins[j].reg_name(o[1].reg) if o[1].type==X86_OP_REG else None
                        val=f.al[j].get(rn) if rn else None; how='%x %s %s'%(f.ins[j].address,f.ins[j].mnemonic,f.ins[j].op_str); break
            line='%X arg%d at %X in %X: '%(v,ix,site,caller)
            if val is None: print(line+'NOT FRAME '+how); continue
            tk=[]
            for j,i in enumerate(f.ins):
                if i.mnemonic=='lea' and slot(f,j,i.operands[1])==val: tk.append('%x'%i.address)
            print(line+'frame %+#x (entry rsp%s), lea at %s'%(val,' home' if 8<=val<0x28 else '',tk))
