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
            if c==0x14005CDB0 and rd: r.setdefault('str',[]).append(cstr(rd)); rd=None
            if c==0x1414DFAEC: r['atexit']=r['lastrcx']
            if c==0x1414DFC8C: r['guard']=r['lastrcx']
    r['store']=store; r['seq']=seq
    return r
def main(va):
    r=info(va); return r
if __name__=="__main__":
    o='140C773F0 140627090 140151210 140626D70 1401518D0 140C5CD20 140626720 140627AB0 140625CC0 140626A40 140627390 14064ADF0 14064AAA0 140186930 140627DD0 140493910 140625FE0 1405F9630 140C82780 14064ECB0 140060D80 1405F5860 140C449D0 140151510 140C43370 1406276E0 140625400 140626330 1406239B0 140624FF0 140623DB0 1406246D0 1401ACA00 140624210 140624B30 1406257F0 140600A10 140489C90 140600470'.split()
    for v in o:
        r=info(int(v,16)); print(v,F[int(v,16)],r.get('str'),{k[1]:x for k,x in r['store'].items()},[hex(c)[4:] if c else 'r9' for c in r['seq']])
