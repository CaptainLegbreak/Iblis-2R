"""independent check of stackargs.room(): the enlarged copy must be the same program, instruction for instruction, with the frame `delta` bytes larger"""
import sys,struct,capstone,capstone.x86 as X
import stackargs,homeslot,ltcg
RSP=homeslot.RSP
def uw(o,s):
    """[(begin idx-able offset, end, flags, [(insn end offset, op, info, value)], handler value)] rel. to section"""
    out=[]
    for t in o.sections:
        if t['name']!='.pdata': continue
        rel={off:idx for off,idx,_ in t['relocs']}
        for off in range(0,len(t['data'])-11,12):
            if off not in rel or o.symbols[rel[off]]['sec']!=s['sec']: continue
            b=o.symbols[rel[off]]['value']+struct.unpack_from('<i',t['data'],off)[0]; e=o.symbols[rel[off+4]]['value']+struct.unpack_from('<i',t['data'],off+4)[0]
            q=o.symbols[rel[off+8]]; p=q['value']+struct.unpack_from('<i',t['data'],off+8)[0]; sx=o.sections[q['sec']-1]; d=sx['data']
            n=d[p+2]; k=0; c=[]
            while k<n:
                a,b2=d[p+4+2*k],d[p+5+2*k]; op,info=b2&15,b2>>4; w=struct.unpack_from('<H',d,p+6+2*k)[0] if k+1<n else None
                if op==0: c.append((b+a,'push',info,0)); k+=1
                elif op==1 and info==0: c.append((b+a,'alloc',0,8*w)); k+=2
                elif op==2: c.append((b+a,'alloc',0,8*info+8)); k+=1
                elif op==4: c.append((b+a,'save',info,8*w)); k+=2
                elif op==8: c.append((b+a,'savex',info,16*w)); k+=2
                else: raise ValueError('uw op %d'%op)
            q2=p+4+2*(n+n%2); tail=[(r[0]-q2,r[1],r[2]) for r in sx['relocs'] if r[0]>=q2]
            out.append((b,e,d[p]>>3,b+d[p+1],d[p+3],c,tail,bytes(d[q2:]),[r for r in sx['relocs'] if r[0]<q2]))
    return out
def depths(L,rel):
    """stack depth before each instruction along the control flow; None where nothing leads"""
    at={i.address:k for k,i in enumerate(L)}; D=[None]*len(L); st=[(0,0,None)]; bad=False
    while st:
        k,d,r11=st.pop()
        while k<len(L):
            if D[k] is not None:
                if D[k]!=d: raise ValueError('two depths at %x'%L[k].address)
                break
            D[k]=d; i=L[k]; o=i.operands
            if i.id==X.X86_INS_PUSH: d+=8
            elif i.id==X.X86_INS_POP: d-=8
            elif i.id in(X.X86_INS_SUB,X.X86_INS_ADD) and o[0].type==X.X86_OP_REG and o[0].reg==X.X86_REG_RSP: d+=o[1].imm if i.id==X.X86_INS_SUB else -o[1].imm
            elif i.id==X.X86_INS_LEA and o[0].reg==X.X86_REG_R11 and o[1].mem.base==X.X86_REG_RSP: r11=d-o[1].mem.disp
            elif i.id==X.X86_INS_MOV and o[0].type==o[1].type==X.X86_OP_REG and o[0].reg==X.X86_REG_RSP: 
                if o[1].reg!=X.X86_REG_R11 or r11 is None: raise ValueError('rsp from %s'%i)
                d=r11
            elif any(r in RSP for r in i.regs_access()[1]) and i.id not in (X.X86_INS_CALL,X.X86_INS_RET): raise ValueError('rsp in %s'%i)
            if i.id==X.X86_INS_RET or i.id==X.X86_INS_INT3: break
            if i.group(capstone.CS_GRP_JUMP):
                t=o[0].imm if o[0].type==X.X86_OP_IMM and not any(q in rel for q in range(i.address,i.address+i.size)) else None
                if t in at: st.append((at[t],d,r11))
                if i.id==X.X86_INS_JMP: break
            k+=1
    return D
def check(o,s,n,ns,delta):
    a0,a1=stackargs._span(o,s); b0,b1=stackargs._span(n,ns); md=ltcg._md()
    A=list(md.disasm(bytes(o.sections[s['sec']-1]['data'][a0:a1]),a0)); B=list(md.disasm(bytes(n.sections[ns['sec']-1]['data'][b0:b1]),b0))
    bad=[]
    if len(A)!=len(B): return ['count %d %d'%(len(A),len(B))]
    if A[-1].address+A[-1].size!=a1 or B[-1].address+B[-1].size!=b1: return ['tail']
    if o.sections[s['sec']-1]['data'][a1:]!=n.sections[ns['sec']-1]['data'][b1:]: bad.append('behind')
    ro={x[0] for x in o.sections[s['sec']-1]['relocs']}; rn={x[0] for x in n.sections[ns['sec']-1]['relocs']}
    try: da,db=depths(A,ro),depths(B,rn)
    except ValueError as e: return ['depth: '+str(e)]
    if [x is None for x in da]!=[x is None for x in db]: bad.append('reach')
    un=sum(x is None for x in da); db=[0 if x is None else x for x in db]; q=homeslot._depths(A)[0]; mis=[i.address for i,x,y in zip(A,da,q) if x is not None and x!=y and any(z.type==X.X86_OP_MEM and z.mem.base in RSP for z in i.operands)]
    if mis: bad.append('room misjudges the depth at '+' '.join('%x'%m for m in mis[:3]))
    da=[-1 if x is None else x for x in da]; db=[-1 if a==-1 else x for a,x in zip(da,db)]
    ia={i.address:k for k,i in enumerate(A)}; ib={i.address:k for k,i in enumerate(B)}; ia[a1]=ib[b1]=len(A)
    full=max(da); 
    # value of rbp from the entry's rsp where it is made
    def rb(L,D):
        for k,i in enumerate(L):
            if i.id==X.X86_INS_LEA and i.operands[0].reg==X.X86_REG_RBP and i.operands[1].mem.base==X.X86_REG_RSP: return k,i.operands[1].mem.disp-D[k]
        return None,None
    ka,ra=rb(A,da); kb,rbb=rb(B,db)
    if ka!=kb: bad.append('rbp made elsewhere')
    RA={}; 
    for S,L,I,ref in ((o.sections[s['sec']-1],A,ia,0),(n.sections[ns['sec']-1],B,ib,1)):
        import bisect
        h=[i.address for i in L]; r=[]
        for off,idx,kind in S['relocs']:
            if h[0]<=off<(a1,b1)[ref]:
                k=bisect.bisect_right(h,off)-1; r.append((k,L[k].address+L[k].size-off,idx,kind,bytes(S['data'][off:off+4])))
            else: r.append((off-(a1,b1)[ref] if off>=(a1,b1)[ref] else off,idx,kind))
        RA[ref]=r
    if RA[0]!=RA[1]: bad.append('relocs')
    args=0
    for k,(i,j) in enumerate(zip(A,B)):
        if i.id!=j.id or i.prefix!=j.prefix or len(i.operands)!=len(j.operands): bad.append('insn %s | %s'%(i,j)); continue
        body=da[k]==full
        if db[k]-da[k]!=(delta if body else 0): bad.append('depth +%x'%i.address)
        for x,y in zip(i.operands,j.operands):
            if x.type!=y.type or x.size!=y.size: bad.append('op %s %s'%(i,j)); continue
            if x.type==X.X86_OP_REG and x.reg!=y.reg: bad.append('reg %s | %s'%(i,j))
            if x.type==X.X86_OP_IMM:
                if i.group(capstone.CS_GRP_JUMP):
                    if x.imm in ia or y.imm in ib:
                        if ia.get(x.imm)!=ib.get(y.imm): bad.append('jump %s | %s'%(i,j))
                    elif x.imm-i.address-i.size!=y.imm-j.address-j.size: bad.append('jump out %s | %s'%(i,j))
                elif i.id==X.X86_INS_CALL:
                    if x.imm-i.address-i.size!=y.imm-j.address-j.size: bad.append('call')
                elif i.operands[0].type==X.X86_OP_REG and i.operands[0].reg in RSP and i.id in (X.X86_INS_ADD,X.X86_INS_SUB):
                    if y.imm-x.imm!=delta: bad.append('frame')
                elif x.imm!=y.imm: bad.append('imm %s | %s'%(i,j))
            if x.type==X.X86_OP_MEM:
                p,q=x.mem,y.mem
                if p.segment!=q.segment or p.scale!=q.scale and p.index or p.index!=q.index: bad.append('mem %s | %s'%(i,j)); continue
                def ent(m,D,r):
                    if m.base==X.X86_REG_RSP: return m.disp-D
                    if m.base==X.X86_REG_RBP and r is not None and body: return m.disp+r
                e,f=ent(p,da[k],ra),ent(q,db[k],rbb)
                if (e is None)!=(f is None): bad.append('base %s | %s'%(i,j)); continue
                if e is None:
                    if p.base!=q.base or p.disp!=q.disp: bad.append('mem2 %s | %s'%(i,j))
                elif k==ka:
                    if ra-rbb!=delta: bad.append('rbp value')
                elif e!=f:
                    # only an outgoing argument may keep its place above rsp
                    if body and e+da[k]==f+db[k] and p.base==q.base==X.X86_REG_RSP and x is i.operands[0] and i.id!=X.X86_INS_LEA: args=max(args,e+da[k]+x.size)
                    else: bad.append('slot %s | %s'%(i,j))
        if ia and i.id in (X.X86_INS_CALL,X.X86_INS_RET) and i.bytes[0]!=j.bytes[0]: bad.append('call kind')
    lo=min([(o2.mem.disp if o2.mem.base==X.X86_REG_RSP else o2.mem.disp+ra+full) for k,i in enumerate(A) if da[k]==full for o2 in i.operands if o2.type==X.X86_OP_MEM and (o2.mem.base==X.X86_REG_RSP or o2.mem.base==X.X86_REG_RBP and ra is not None)
        and not (B[k].operands and 0) and any(1 for z in [0]) and (o2.mem.disp if o2.mem.base==X.X86_REG_RSP else o2.mem.disp+ra+full)>=args] or [1<<30])
    if args and lo<args: bad.append('argument over a local')
    try: u,v=uw(o,s),uw(n,ns)
    except ValueError as e: return bad+[str(e)]
    if len(u)!=len(v): bad.append('uw entries')
    for x,y in zip(u,v):
        if (ia.get(x[0]),ia.get(x[1]),x[2],ia.get(x[3]),x[4])!=(ib.get(y[0]),ib.get(y[1]),y[2],ib.get(y[3]),y[4]): bad.append('uw head %s %s'%(x[:5],y[:5]))
        if [(ia.get(c[0]),)+c[1:3]+(c[3]+(delta if c[1]!='push' else 0),) for c in x[5]]!=[(ib.get(c[0]),)+c[1:] for c in y[5]]: bad.append('uw codes %s %s'%(x[5],y[5]))
        if x[6]!=y[6] or x[8]!=y[8]: bad.append('uw relocs')
        if x[2] and x[2]!=4:
            if struct.unpack('<I',x[7][4:8])[0]+delta!=struct.unpack('<I',y[7][4:8])[0] or x[7][:4]!=y[7][:4] or len(x[7])!=len(y[7]): bad.append('cookie')
        elif x[2]==4:
            # the parent's entry: begin and end in the moved code (addend of a symbol), its record unmoved
            def ch(o2,ix,z):
                r={r[0]:r[1] for r in z[6]}; w=struct.unpack_from('<iii',z[7],0)
                return ix.get(o2.symbols[r[0]]['value']+w[0],'?'),ix.get(o2.symbols[r[4]]['value']+w[1],'?'),r[8],w[2],z[7][12:]
            if ch(o,ia,x)!=ch(n,ib,y) or '?' in ch(o,ia,x): bad.append('chain %s %s'%(ch(o,ia,x),ch(n,ib,y)))
        elif x[7]!=y[7]: bad.append('uw tail')
    for t,w in zip(o.sections,n.sections):
        if t['name'] not in ('.pdata','.xdata') and t is not o.sections[s['sec']-1] and (t['data']!=w['data'] or t['relocs']!=w['relocs']): bad.append('other section '+t['name'])
    return bad
