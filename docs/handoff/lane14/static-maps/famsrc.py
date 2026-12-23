import sys,re; ARG=sys.argv[1:]
sys.path.insert(0,'/home/claude/v'); import famgen as G
from capstone import x86 as X
T=open('/home/claude/iblis-2r/work/1404E00F0/candidate.cpp').read()
def full(a): return '%016X'%a
def const_vals(va):
    s=G.img[G.off(va):G.off(va)+G.F[va]]; reg={}; st={}; base=None; loop=None; dt=None; after=False; reh=None
    for i in G.md.disasm(s,va):
        o=i.operands
        if i.mnemonic=='xor' and o[0].type==X.X86_OP_REG and o[1].type==X.X86_OP_REG and o[0].reg==o[1].reg: reg[i.reg_name(o[0].reg)]=0
        elif i.mnemonic=='mov' and o[0].type==X.X86_OP_REG and o[1].type==X.X86_OP_IMM: reg[i.reg_name(o[0].reg)]=o[1].imm
        elif i.mnemonic=='mov' and o[0].type==X.X86_OP_MEM and o[0].size==4 and o[0].mem.base in(X.X86_REG_RSP,X.X86_REG_RBP) and not after:
            st[o[0].mem.disp]=o[1].imm if o[1].type==X.X86_OP_IMM else reg[i.reg_name(o[1].reg)]
        if i.mnemonic=='movss' and o[0].type==X.X86_OP_MEM and o[0].mem.base==X.X86_REG_RIP and base is None: base=i.address+i.size+o[0].mem.disp-0x18
        if i.mnemonic=='call' and i.op_str.startswith('0x'):
            c=int(i.op_str,16)
            if c==0x140064860: after=True
            elif after and reh is None: reh=c
            if c==0x14156E12C: dt=last
            last=c
    return st,base,reh,dt
def gen(va,desc=None):
    v='%09X'%va; r=G.info(va); st,base,reh,dt=const_vals(va); names=r['str']; 
    ks=list(st)[:len(names)]; vals=[st[k] for k in ks]
    vals=[x-(1<<32) if x>=0xF0000000 else x for x in vals]
    t=T.replace('1404E00F0',v).replace('0000000141F96290',full(base+8)).replace('0000000141F96288',full(base)).replace('0000000141F9627C',full(r['guard'])).replace('00000001415B41E0',full(r['atexit'])).replace('1404E1FB0','%09X'%reh)
    if dt!=0x140064A00: t=t.replace('0x0000000140064A00','0x'+full(dt))
    t=t.replace('{ { "Undefined", 0 }, { "Light", 1 }, { "Medium", 2 }, { "Heavy", 3 }, }','{\n'+''.join('                { "%s", %s },\n'%(n,hex(x) if x>=0x1000 else x) for n,x in zip(names,vals))+'            }')
    t=re.sub(r"// The armour weights' values by name, built on first use\.",'// The values by name, built on first use: %s.'%', '.join(names[:4])+(' and so on' if len(names)>4 else ''),t).replace('. and','and')
    return t,reh
if __name__=='__main__':
    import os,subprocess
    for v in ARG:
        t,reh=gen(int(v,16)); os.makedirs(f'/home/claude/iblis-2r/work/{v}',exist_ok=True); open(f'/home/claude/iblis-2r/work/{v}/candidate.cpp','w').write(t)
        print(v,'%09X:0'%reh)
