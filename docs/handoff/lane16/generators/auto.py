"""reads the links out of a function of the 0x141083170 kind by following its registers and stack. python3 auto.py VA -> list"""
import sys,re,json
sys.path.insert(0,'/root/scripts'); sys.path.insert(0,'/root/s/eq'); import scanmem as M
from capstone.x86 import *
F={int(f[0],16):f[1] for f in json.load(open('/home/claude/iblis-2r/build/functions.json'))['functions']}
def cstr(va):
    if va is None: return None
    o=M.off(va-0x140000000); 
    if not o: return None
    return M.data[o:o+200].split(b'\0')[0].decode('latin1')
def links(va):
    R={}; MEM={}; out=[]; n=F[va]; o=M.off(va-0x140000000); fresh=set()
    md=M.md; md.detail=True
    rsp=0
    base={}
    def key(op):
        b=md.reg_name(op.mem.base) if op.mem.base else None
        if op.mem.index: return None
        if b=='rsp': return op.mem.disp
        if b=='rbp' and 'rbp' in base: return base['rbp']+op.mem.disp
        return None
    for i in md.disasm(M.data[o:o+n],va):
        ops=i.operands; m=i.mnemonic
        if m=='lea':
            d=md.reg_name(ops[0].reg)
            if ops[1].mem.base==X86_REG_RIP: R[d]=('k',i.address+i.size+ops[1].mem.disp,i.address)
            else:
                b=md.reg_name(ops[1].mem.base) if ops[1].mem.base else None
                if d=='rbp' and not ops[1].mem.index: base['rbp_raw']=(b,ops[1].mem.disp)
                k=key(ops[1]); R[d]=('s',k) if k is not None else None
                if b in('rsp','rbp') or d=='rbp': pass
        elif m=='sub' and i.op_str.startswith('rsp,'):
            sz=ops[1].imm if ops[1].type==X86_OP_IMM else R.get('raxsz',0)
            b,d=base['rbp_raw']; base['rbp']=sz+d if b=='rsp' else None
            if b=='r11': base['rbp']=None; base['r11d']=(sz,d)
            if b=='r11':
                # r11 = rsp at entry; pushes before the sub
                base['rbp']=sz+base['push']*8+d
        elif m=='push': base['push']=base.get('push',0)+1
        elif m=='mov' and ops[0].type==X86_OP_REG:
            d=md.reg_name(ops[0].reg)
            if ops[1].type==X86_OP_REG: R[d]=R.get(md.reg_name(ops[1].reg))
            elif ops[1].type==X86_OP_IMM: 
                R[d]=None
                if d=='eax': R['raxsz']=ops[1].imm; R['rax']=None
            else: 
                R[d]=None
                if d=='eax': R['rax']=None
        elif m=='mov' and ops[0].type==X86_OP_MEM:
            k=key(ops[0])
            if k is not None: 
                MEM[k]=R.get(md.reg_name(ops[1].reg)) if ops[1].type==X86_OP_REG else ('i',ops[1].imm); fresh.add(k)
        elif m in('xor',) : 
            
                d=md.reg_name(ops[0].reg)
                if i.op_str.split(', ')[0]==i.op_str.split(', ')[1]:
                    R[d]=('i',0)
                    if d.startswith('r') and d.endswith('d'): R[d[:-1]]=('i',0)
        elif m=='call':
            t=ops[0].imm if ops[0].type==X86_OP_IMM else 0
            if t==0x1407e3d30:
                nm=MEM.get(R['r8'][1]); sc=MEM.get(R['rdx'][1]); cur={'name':cstr(nm[1]) if nm else None,'len':MEM.get(R['r8'][1]+8),'scope':cstr(sc[1]) if sc else None,'slen':MEM.get(R['rdx'][1]+8),'at':hex(i.address)}
                snap=dict(MEM); fr=set(fresh); fresh.clear()
            elif t==0x1407e3b20:
                b=R['r8'][1]; u=snap.get(b); f=snap.get(b+8)
                cur.update(unpack=u and (hex(u[1]),u[2]),fn=f and (hex(f[1]),f[2]),newu=b in fr,newf=b+8 in fr,newi=b+16 in fr,idx=snap.get(b+16)); out.append(cur)
            for r in('rax','rcx','rdx','r8','r9','r10','r11'): R[r]=None
    return out
if __name__=='__main__':
    for c in links(int(sys.argv[1],16)): print(c)
