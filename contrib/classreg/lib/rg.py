import sys; pass
_a=sys.argv[1:]; sys.argv=['x','1410FA190']
import io,contextlib
with contextlib.redirect_stdout(io.StringIO()): import dasm
import capstone
from capstone.x86 import *
C=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); C.detail=True
def cs(a,n=6000):
    b=dasm.rd(a,n).split(b'\0')[0]
    return b.decode('latin1')
RN={}
RN['rsp']='rsp'
for i,(q,d,w,b) in enumerate([('rax','eax','ax','al'),('rbx','ebx','bx','bl'),('rcx','ecx','cx','cl'),('rdx','edx','dx','dl'),('rsi','esi','si','sil'),('rdi','edi','di','dil'),('rbp','ebp','bp','bpl')]+[('r%d'%k,'r%dd'%k,'r%dw'%k,'r%db'%k) for k in range(8,16)]):
    for x in (q,d,w,b): RN[x]=q
def events(va):
    """linear symbolic walk; yields (off,kind,...)"""
    n=dasm.F[va]; dp=0; R={'rcx':('obj',0)}; S={}; ev=[]; ctr=0
    def rd(o,i):
        if o.type==X86_OP_IMM: return ('imm',o.imm)
        if o.type==X86_OP_REG:
            nm=i.reg_name(o.reg)
            return R.get(RN.get(nm,nm),('?',nm))
        m=o.mem; b=i.reg_name(m.base) if m.base else None
        if b=='rip': return ('g',i.address+i.size+m.disp)
        if b=='rsp': return S.get(m.disp-dp,('stk',m.disp-dp))
        bv=R.get(b,('?',b))
        if bv[0]=='sp': return S.get(bv[1]+m.disp,('stk',bv[1]+m.disp))
        return ('load',bv,m.disp)
    for i in C.disasm(dasm.rd(va,n),va):
        off=i.address-va; o=i.operands; mn=i.mnemonic
        if mn=='call':
            t=o[0].imm if o[0].type==X86_OP_IMM else rd(o[0],i)
            if t==0x14156ED20: continue
            ctr+=1
            ev.append((off,'call',t,{r:R.get(r,('?',r)) for r in('rcx','rdx','r8','r9')},ctr))
            for r in('rcx','rdx','r8','r9','r10','r11'): R.pop(r,None)
            R['rax']=('ret',ctr)
        elif mn=='xor' and o[0].type==X86_OP_REG and o[1].type==X86_OP_REG and o[0].reg==o[1].reg: R[RN[i.reg_name(o[0].reg)]]=('imm',0)
        elif mn=='lea':
            m=o[1].mem; b=i.reg_name(m.base); d=RN[i.reg_name(o[0].reg)]
            if b=='rip': R[d]=('addr',i.address+i.size+m.disp)
            elif b=='rsp': R[d]=('sp',m.disp-dp)
            else:
                v=R.get(b,('?',b)); 
                R[d]=(v[0],v[1]+m.disp)+tuple(v[2:]) if v[0]in('obj','imm','sp','addr') and not m.index else ('plus',v,m.disp)
        elif mn in('mov','movabs'):
            if o[0].type==X86_OP_REG:
                R[RN.get(i.reg_name(o[0].reg),'x')]=rd(o[1],i)
            else:
                m=o[0].mem; b=i.reg_name(m.base) if m.base else None; v=rd(o[1],i)
                if b=='rsp': S[m.disp-dp]=v; ev.append((off,'st',('sp',),m.disp-dp,v,o[0].size))
                else:
                    bv=('g',i.address+i.size+m.disp) if b=='rip' else R.get(b,('?',b))
                    if bv[0]=='sp': S[bv[1]+m.disp]=v
                    ev.append((off,'st',bv,m.disp,v,o[0].size))
        elif mn=='push': dp+=8
        elif mn=='sub' and o[0].type==X86_OP_REG and i.reg_name(o[0].reg)=='rsp': dp+=o[1].imm
        elif mn in('add','sub') and o[0].type==X86_OP_REG and o[1].type==X86_OP_IMM and R.get(RN.get(i.reg_name(o[0].reg)),('?',))[0]=='obj':
            d=RN[i.reg_name(o[0].reg)]; R[d]=('obj',R[d][1]+(o[1].imm if mn=='add' else -o[1].imm))
        elif mn[0]=='j': ev.append((off,mn,o[0].imm-va if o[0].type==X86_OP_IMM else None))
        elif mn in('ret','int3','push','pop','nop','test','cmp'): ev.append((off,mn)) if mn=='ret' else None
        else:
            ev.append((off,'op',mn+' '+i.op_str))
            if o and o[0].type==X86_OP_REG and i.reg_name(o[0].reg) in RN: R.pop(RN[i.reg_name(o[0].reg)],None)
    return ev
A7=0x1407E2F70; ADD=0x1407ECDB0
def f(v):
    if v[0]=='addr':
        s=cs(v[1]); return repr(s) if len(s)>1 and s.isprintable() else '%X'%v[1]
    if v[0]=='obj': return 'obj+%X'%v[1]
    if v[0]=='g': return '[%X]'%v[1]
    if v[0]=='imm': return '%X'%v[1]
    if v[0]=='plus': return f(v[1])+'+%X'%v[2]
    if v[0]=='load': return '*(%s+%X)'%(f(v[1]),v[2])
    return ':'.join(str(x) for x in v)
if __name__=='__main__':
    for a in _a:
        print('=====',a)
        for e in events(int(a,16)):
            if e[1]=='call': print('%x call %s'%(e[0],'%X'%e[2] if isinstance(e[2],int) else f(e[2])),{k:f(v) for k,v in e[3].items()},'->',e[4])
            elif e[1]=='st': print('%x   st%d %s+%X = %s'%(e[0],e[5],f(e[2]),e[3],f(e[4])))
            else: print('%x  '%e[0],*e[1:])
