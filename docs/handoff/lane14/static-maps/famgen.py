import sys,re,os,pickle,struct,subprocess
sys.argv=['x','x']; exec(open('/home/claude/s/patsearch.py').read().split("P=re.compile")[0])
import capstone
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); md.detail=True
from capstone import x86 as X
def cstr(a):
    o=off(a); e=img.index(b'\0',o); return img[o:e].decode('latin1')
def f32(a): return struct.unpack_from('<f',img,off(a))[0]
def info(va):
    s=img[off(va):off(va)+F[va]]; I=list(md.disasm(s,va)); r={'calls':[],'glob':[]}
    rd=None; store={}; seq=[]; fl=[]
    for i in I:
        t=None
        for o in i.operands:
            if o.type==X.X86_OP_MEM and o.mem.base==X.X86_REG_RIP: t=i.address+i.size+o.mem.disp
        if i.mnemonic=='lea' and i.reg_name(i.operands[0].reg)=='rdx' and t: rd=t
        if i.mnemonic=='lea' and i.reg_name(i.operands[0].reg)=='rcx' and t: r['lastrcx']=t
        if i.mnemonic=='mov' and i.operands[0].type==X.X86_OP_MEM and i.operands[0].size==4 and i.operands[0].mem.base in(X.X86_REG_RSP,X.X86_REG_RBP) :
            v=i.operands[1]; store[(i.reg_name(i.operands[0].mem.base),i.operands[0].mem.disp)]=v.imm if v.type==X.X86_OP_IMM else 0
        if t and i.mnemonic!='lea': r['glob'].append((i.mnemonic,i.op_str.split(',')[0][:5],t))
        if i.mnemonic=='call':
            c=int(i.op_str,16) if i.op_str.startswith('0x') else None
            seq.append(c)
            if c==0x14005CDA0 and rd: r.setdefault('str',[]).append(cstr(rd)); rd=None
            if c==0x14156E12C: r['atexit']=r['lastrcx']
            if c==0x14156E2CC: r['guard']=r['lastrcx']
    r['store']=store; r['seq']=seq
    return r
def main(va):
    r=info(va); return r
if __name__=="__main__":
    o='140CFA210 140696C20 140185AE0 140696900 1401861A0 140CDD430 1406962B0 140697640 140695850 1406965D0 140696F20 1406BA5A0 1406BA250 1401C8D50 140697960 1404E00F0 140695B70 140668F70 140D04B10 1406BE460 140065C80 1406651A0 140CBFB30 140185DE0 140CBE550 140697270 140694F90 140695EC0 140693540 140694B80 140693940 140694260 1401EF0D0 140693DA0 1406946C0 140695380 1406702C0 1404D63E0 14066FD20'.split()
    for v in o:
        r=info(int(v,16)); print(v,F[int(v,16)],r.get('str'),{k[1]:x for k,x in r['store'].items()},[hex(c)[4:] if c else 'r9' for c in r['seq']])
