"""A stand-in for the few calls tools/pbdecode.py makes to Unicorn: one straight x86-64 interpreter over capstone (no package needed)."""
import capstone, struct
from capstone import x86 as C
UC_ARCH_X86=4; UC_MODE_64=8; UC_HOOK_CODE=4; UC_HOOK_MEM_READ=1024; UC_HOOK_MEM_WRITE=2048
class UcError(Exception): pass
_md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); _md.detail=True
M64=(1<<64)-1
REGS={}
def _init():
    for n,(q,d,w,b,h) in {'a':('rax','eax','ax','al','ah'),'b':('rbx','ebx','bx','bl','bh'),'c':('rcx','ecx','cx','cl','ch'),'d':('rdx','edx','dx','dl','dh'),'si':('rsi','esi','si','sil',None),'di':('rdi','edi','di','dil',None),'bp':('rbp','ebp','bp','bpl',None),'sp':('rsp','esp','sp','spl',None)}.items():
        REGS[q]=(q,8,0);REGS[d]=(q,4,0);REGS[w]=(q,2,0);REGS[b]=(q,1,0)
        if h: REGS[h]=(q,1,8)
    for k in range(8,16):
        q='r%d'%k; REGS[q]=(q,8,0);REGS[q+'d']=(q,4,0);REGS[q+'w']=(q,2,0);REGS[q+'b']=(q,1,0)
_init()
class Uc:
    def __init__(s,a,m): s.r={q:0 for q in {v[0] for v in REGS.values()}}; s.mem={}; s.h={}; s.nh=0; s.cache={}; s.maps=[]; s.xmm={}; s.zf=s.cf=s.sf=s.of=0
    def mem_map(s,b,n,*a): s.maps.append((b,b+n))
    def _pg(s,p):
        g=s.mem.get(p)
        if g is None:
            a=p<<12
            if not any(b<=a<e for b,e in s.maps): raise UcError('unmapped 0x%X'%a)
            g=s.mem[p]=bytearray(4096)
        return g
    def mem_write(s,a,d):
        d=bytes(d); o=0
        while o<len(d):
            p=(a+o)>>12; k=(a+o)&4095; n=min(4096-k,len(d)-o); s._pg(p)[k:k+n]=d[o:o+n]; o+=n
    def mem_read(s,a,n):
        out=bytearray()
        while n>0:
            p=a>>12; k=a&4095; m=min(4096-k,n); out+=s._pg(p)[k:k+m]; a+=m; n-=m
        return out
    def hook_add(s,t,f,*a): s.nh+=1; s.h[s.nh]=(t,f); return s.nh
    def hook_del(s,h): s.h.pop(h,None)
    def emu_stop(s): s.stop=True
    def reg_read(s,n): return s.get(n)
    def reg_write(s,n,v): s.put(n,v)
    def get(s,n): q,z,h=REGS[n]; return (s.r[q]>>h)&((1<<8*z)-1)
    def put(s,n,v):
        q,z,h=REGS[n]; m=(1<<8*z)-1; v&=m
        s.r[q]=v if z>=4 else (s.r[q]&~(m<<h)&M64)|(v<<h)
    def ld(s,a,n):
        for t,f in list(s.h.values()):
            if t==UC_HOOK_MEM_READ: f(s,16,a,n,0,None)
        return int.from_bytes(s.mem_read(a,n),'little')
    def st(s,a,n,v):
        for t,f in list(s.h.values()):
            if t==UC_HOOK_MEM_WRITE: f(s,17,a,n,v,None)
        s.mem_write(a,(v&((1<<8*n)-1)).to_bytes(n,'little'))
    def ea(s,i,o):
        m=o.mem; a=m.disp
        if m.base: a+= i.address+i.size if i.reg_name(m.base)=='rip' else s.get(i.reg_name(m.base))
        if m.index: a+=s.get(i.reg_name(m.index))*m.scale
        return a&M64
    def rd(s,i,o):
        if o.type==C.X86_OP_REG:
            n=i.reg_name(o.reg); return s.xmm.get(n,0) if n.startswith('xmm') else s.get(n)
        if o.type==C.X86_OP_IMM: return o.imm&((1<<8*o.size)-1)
        return s.ld(s.ea(i,o),o.size)
    def wr(s,i,o,v):
        if o.type==C.X86_OP_REG:
            n=i.reg_name(o.reg)
            if n.startswith('xmm'): s.xmm[n]=v
            else: s.put(n,v)
        else: s.st(s.ea(i,o),o.size,v)
    def cc(s,c):
        r={'e':s.zf,'b':s.cf,'s':s.sf,'o':s.of,'l':s.sf!=s.of,'be':s.cf or s.zf,'le':s.zf or s.sf!=s.of}
        if c in r: return bool(r[c])
        n={'ne':'e','ae':'b','ns':'s','no':'o','ge':'l','a':'be','g':'le'}
        if c in n: return not r[n[c]]
        raise UcError('cond '+c)
    def zs(s,v,z): v&=(1<<8*z)-1; s.zf=v==0; s.sf=v>>(8*z-1)&1; return v
    def emu_start(s,pc,end,*a):
        s.stop=False
        while pc!=end:
            for t,f in list(s.h.values()):
                if t==UC_HOOK_CODE: f(s,pc,1,None)
            if s.stop: return
            i=s.cache.get(pc)
            if i is None: i=s.cache[pc]=next(_md.disasm(bytes(s.mem_read(pc,15)),pc),None)
            if i is None: raise UcError('decode 0x%X'%pc)
            pc=s.step(i)
        for t,f in list(s.h.values()):
            if t==UC_HOOK_CODE: f(s,pc,1,None)
    def step(s,i):
        m=i.mnemonic; o=i.operands; nx=i.address+i.size
        if m in('mov','movabs','movups','movaps','movdqa','movdqu','movq','movd','movss','movsd'): s.wr(i,o[0],s.rd(i,o[1]))
        elif m=='movzx': s.wr(i,o[0],s.rd(i,o[1]))
        elif m in('movsxd','movsx'):
            v=s.rd(i,o[1]); z=8*o[1].size; s.wr(i,o[0],v-(1<<z) if v>>(z-1) else v)
        elif m=='lea': s.wr(i,o[0],s.ea(i,o[1]))
        elif m in('test','and','or','xor'):
            if m=='xor' and o[0].type==o[1].type==C.X86_OP_REG and o[0].reg==o[1].reg: v=0
            else:
                a,b=s.rd(i,o[0]),s.rd(i,o[1]); v=a^b if m=='xor' else a|b if m=='or' else a&b
            s.zs(v,o[0].size); s.cf=s.of=0
            if m!='test': s.wr(i,o[0],v)
        elif m=='xorps' or m=='pxor' : s.wr(i,o[0],s.rd(i,o[0])^s.rd(i,o[1]))
        elif m in('cmp','sub','sbb','add','adc','inc','dec','neg'):
            z=o[0].size; M=(1<<8*z)-1; a=s.rd(i,o[0]); b=1 if m in('inc','dec') else s.rd(i,o[1]) if m!='neg' else a
            if m=='neg': a=0
            c=s.cf if m in('sbb','adc') else 0; sg=lambda x:x>>(8*z-1)&1; oc=s.cf
            if m in('add','adc','inc'): v=a+b+c; s.cf=v>M; r=v&M; s.of=sg(a)==sg(b)!=sg(r)
            else: v=a-b-c; s.cf=v<0; r=v&M; s.of=sg(a)!=sg(b) and sg(r)!=sg(a)
            s.zs(r,z)
            if m in('inc','dec'): s.cf=oc
            if m!='cmp': s.wr(i,o[0],r)
        elif m in('shr','shl','sar','sal'):
            z=8*o[0].size; a=s.rd(i,o[0]); n=(s.rd(i,o[1]) if len(o)>1 else 1)&(63 if z==64 else 31)
            if n:
                if m=='shr': s.cf=a>>(n-1)&1; v=a>>n
                elif m=='sar': a-=(1<<z) if a>>(z-1) else 0; s.cf=a>>(n-1)&1; v=a>>n
                else: v=a<<n; s.cf=v>>z&1
                s.zs(v,o[0].size); s.wr(i,o[0],v)
        elif m=='bt': s.cf=s.rd(i,o[0])>>(s.rd(i,o[1])%(8*o[0].size))&1
        elif m=='bsr': v=s.rd(i,o[1]); s.zf=v==0; v and s.wr(i,o[0],v.bit_length()-1)
        elif m=='imul' and len(o)>=2:
            a=s.rd(i,o[-2]); b=s.rd(i,o[-1]); s.wr(i,o[0],a*b)
        elif m in('cdq','cqo'): z=32 if m=='cdq' else 64; s.put('edx' if z==32 else 'rdx',-1 if s.get('eax' if z==32 else 'rax')>>(z-1) else 0)
        elif m=='push': v=s.rd(i,o[0]); s.r['rsp']-=8; s.st(s.r['rsp'],8,v)
        elif m=='pop': v=s.ld(s.r['rsp'],8); s.r['rsp']+=8; s.wr(i,o[0],v)
        elif m=='ret': v=s.ld(s.r['rsp'],8); s.r['rsp']+=8; return v
        elif m=='call': s.r['rsp']-=8; s.st(s.r['rsp'],8,nx); return s.rd(i,o[0])
        elif m=='jmp': return s.rd(i,o[0])
        elif m[0]=='j': return o[0].imm if s.cc(m[1:]) else nx
        elif m.startswith('set'): s.wr(i,o[0],int(s.cc(m[3:])))
        elif m.startswith('cmov'):
            v=s.rd(i,o[1]); s.wr(i,o[0],v if s.cc(m[4:]) else s.rd(i,o[0]))
        elif m=='nop': pass
        else: raise UcError('no %s at 0x%X'%(m,i.address))
        return nx
