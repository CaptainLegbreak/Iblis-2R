# unused.py CALLEE:ARG... : does the callee read the argument (address-order scan), and do call sites set it (stack args: a store to the slot since the last call)
import sys,re,struct,bisect
sys.path[:0]=['/home/claude/iblis-2r/tools','/home/claude/iblis-2r/contrib/families/near']
from img import rd
from common import functions
from capstone import *
from capstone.x86 import *
F=functions(); S=sorted((int(k,16),v['size']) for k,v in F.items()); A=[a for a,_ in S]
md=Cs(CS_ARCH_X86,CS_MODE_64); md.detail=True
FAM=[{X86_REG_RCX,X86_REG_ECX,X86_REG_CX,X86_REG_CL,X86_REG_CH},{X86_REG_RDX,X86_REG_EDX,X86_REG_DX,X86_REG_DL,X86_REG_DH},{X86_REG_R8,X86_REG_R8D,X86_REG_R8W,X86_REG_R8B},{X86_REG_R9,X86_REG_R9D,X86_REG_R9W,X86_REG_R9B}]
XM=[X86_REG_XMM0,X86_REG_XMM1,X86_REG_XMM2,X86_REG_XMM3]
IMG=rd(0x140001000,0x15db000)
def callers(c):
    o=[]
    for op in(0xe8,0xe9):
        i=IMG.find(bytes([op])); t=c-0x140001000-5
        while i>=0:
            if i+5<=len(IMG) and struct.unpack_from('<i',IMG,i+1)[0]==t-i: o.append(0x140001000+i)
            i=IMG.find(bytes([op]),i+1)
    return o
def callee(c,a):
    I=list(md.disasm(rd(c,F['0x%016X'%c]['size']),c))
    if a<4:
        for i in I:
            r,w=i.regs_access()
            zero=i.mnemonic=='xor' and len(i.operands)==2 and i.operands[0].type==X86_OP_REG and i.operands[1].type==X86_OP_REG and i.operands[0].reg==i.operands[1].reg
            if XM[a] in r and i.mnemonic[:4]!='xorp' : return 'xmm read at +%X: %s %s'%(i.address-c,i.mnemonic,i.op_str)
            if set(r)&FAM[a] and not zero: return 'READ at +%X: %s %s'%(i.address-c,i.mnemonic,i.op_str)
            if set(w)&FAM[a]: return 'unused (first written at +%X)'%(i.address-c)
            if i.mnemonic=='call': return 'passes a call at +%X first: %s'%(i.address-c,i.op_str)
            if i.mnemonic=='jmp' and i.op_str.startswith('0x') and not c<=int(i.op_str,16)<c+F['0x%016X'%c]['size']: return 'tail jump first: %s'%i.op_str
        return 'unused (never touched)'
    sp=0; al=None; hit=[]
    slot=0x28+8*(a-4)
    push=0; sub=0; fp=None
    for i in I:
        if i.mnemonic=='push': push+=8
        if i.mnemonic=='sub' and i.op_str.startswith('rsp,') and not sub: sub=int(i.op_str.split(', ')[1],0)
        if i.mnemonic=='lea' and 'rsp' in i.op_str and re.match(r'(rbp|r11), \[rsp( [+-] 0x\w+)?\]',i.op_str) and fp is None:
            m=re.match(r'(rbp|r11), \[rsp(?: ([+-]) (0x\w+))?\]',i.op_str); fp=(m[1],push+sub-(int(m[3],16)*(1 if m[2]=='+' else -1) if m[2] else 0))
        if i.mnemonic=='mov' and i.op_str in('rax, rsp','r11, rsp') and fp is None: fp=(i.op_str[:3],push+sub)
        for o in i.operands:
            if o.type==X86_OP_MEM:
                b=i.reg_name(o.mem.base) if o.mem.base else ''
                off=o.mem.disp-(push+sub) if b=='rsp' else o.mem.disp-fp[1] if fp and b==fp[0] else None
                if off==slot and i.mnemonic!='lea' or off==slot: hit.append('+%X %s %s'%(i.address-c,i.mnemonic,i.op_str))
    return 'slot uses: '+('; '.join(hit[:4]) or 'none')
def sites(c,a):
    o=[]
    for s in callers(c):
        k=bisect.bisect(A,s)-1; f,z=S[k]
        if not f<=s<f+z: continue
        I=[i for i in md.disasm(rd(f,z),f) if i.address<=s]
        if not I or I[-1].address!=s: o.append('%X?'%s); continue
        h='no'
        for i in reversed(I[:-1]):
            if i.mnemonic in('call','ret','jmp'): break
            if a>=4 and re.search(r'^\w+ ptr \[rsp \+ 0x%x\],'%(0x20+8*(a-4)),i.op_str) and i.mnemonic.startswith('mov'): h='SET %s %s'%(i.mnemonic,i.op_str); break
        o.append('%X in %X: %s'%(s,f,h))
    return o
for x in sys.argv[1:]:
    c,a=x.split(':'); c=int(c,16); a=int(a)
    print('%X arg %d: callee %s'%(c,a,callee(c,a)))
    if a>=4:
        q=sites(c,a); st=[z for z in q if 'SET' in z or '?' in z]; print('   sites %d, set/unsure %d %s'%(len(q),len(st),st[:3]))
