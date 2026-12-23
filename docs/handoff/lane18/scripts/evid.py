"""evid.py CALLEE ARG ... pairs from /tmp/need.txt: are all references direct calls? sites? set?"""
import sys,struct,re,json,collections; sys.path.insert(0,'/home/claude/iblis-2r/tools'); import common,capstone,os
os.chdir('/home/claude/iblis-2r')
need=json.load(open('/tmp/need.json')) # {callee:[args]}
C={int(k,16):v for k,v in need.items()}
raw=open('/home/claude/image/d2r95032.pe','rb').read()
pe=common.Image('/home/claude/image/d2r95032.pe'); F=common.functions(); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); md.detail=True
ptr=collections.Counter()
for m in range(0,len(raw)-8,8):
    q=struct.unpack_from('<Q',raw,m)[0]
    if q in C: ptr[q]+=1
RG=[('rcx','ecx','cx','cl'),('rdx','edx','dx','dl'),('r8','r8d','r8w','r8b'),('r9','r9d','r9w','r9b')]
S=collections.defaultdict(list); other=collections.Counter()
for k,v in F.items():
    a=int(k,16); b=pe.read(a-0x140000000,v['size']); hit=False
    for i in range(len(b)-3):
        if a+i+4+struct.unpack_from('<i',b,i)[0] in C: hit=True; break
    if not hit: continue
    L=list(md.disasm(b,a))
    for n,x in enumerate(L):
        for o in x.operands:
            t=None
            if o.type==capstone.x86.X86_OP_IMM: t=o.imm
            elif o.type==capstone.x86.X86_OP_MEM and o.mem.base==capstone.x86.X86_REG_RIP: t=x.address+x.size+o.mem.disp
            if t not in C: continue
            if x.mnemonic not in('call','jmp') or o.type!=capstone.x86.X86_OP_IMM: other[t]+=1; continue
            for g in C[t]:
                st='unset'
                for y in reversed(L[:n]):
                    if y.mnemonic=='call': break
                    w=y.op_str.split(',')[0]
                    if y.mnemonic in('cmp','test','push'): continue
                    if g<4 and (w in RG[g] or w=='xmm%d'%g): st='SET %s %s'%(y.mnemonic,y.op_str); break
                    if g>3 and w.endswith('[rsp + 0x%x]'%(0x20+8*(g-4))): st='SET %s'%y.op_str; break
                    if y.mnemonic=='sub' and w=='rsp': st='entry'; break
                    if y.address==a: st='entry'
                else: st='entry' if st=='unset' else st
                S[t,g].append(('%X'%x.address,x.mnemonic,st))
for (t,g),l in sorted(S.items()): print('%X arg %d sites %d set %d entry %d tail %d ptr %d other %d | %s'%(t,g,len(l),sum(z[2][:3]=='SET' for z in l),sum(z[2]=='entry' for z in l),sum(z[1]=='jmp' for z in l),ptr[t],other[t],'; '.join('%s %s'%(z[0],z[2]) for z in l if z[2]!='unset')[:200]))
