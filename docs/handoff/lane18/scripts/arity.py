"""arity.py lo hi : near misses whose source declares a callee with fewer parameters than the callee reads (rcx, rdx, r8, r9 read before written)"""
import sys; A_=sys.argv[:]; sys.argv=['x']; exec(open('/home/claude/scripts/argcheck.py').read().split("if __name__=='__main__'")[0])
dm={}
def reads_def(v,p):
    if (v,p) in dm: return dm[v,p]
    dm[v,p]=False; L=dis(v); at={i.address:k for k,i in enumerate(L)}; todo=[0]; seen=set(); regs=ltcg.ARG_REGS[p]; r=False
    while todo:
        k=todo.pop()
        if k in seen or k>=len(L): continue
        seen.add(k); i=L[k]
        if i.mnemonic=='xor' and len(i.operands)==2 and i.operands[0].type==x86.X86_OP_REG and i.operands[1].type==x86.X86_OP_REG and i.operands[0].reg==i.operands[1].reg and i.operands[0].reg in regs: continue
        if i.group(capstone.CS_GRP_CALL) or i.group(capstone.CS_GRP_JUMP):
            o=i.operands[0]
            if o.type!=x86.X86_OP_IMM: 
                if ltcg._reads(i,regs) : r=True; break
                continue
            t=va_key(o.imm)
            if o.imm not in at:
                if t in F and t!=v and reads_def(t,p): r=True; break
            else: todo.append(at[o.imm])
            if i.mnemonic in('jmp','call'): continue
            todo.append(k+1); continue
        if ltcg._reads(i,regs): r=True; break
        if ltcg._writes(i,regs) or i.group(capstone.CS_GRP_RET): continue
        todo.append(k+1)
    dm[v,p]=r; return r
lo,hi=int(A_[1]),int(A_[2]); seen=set()
def split(s):
    d=0; n=1
    for c in s:
        if c in '(<': d+=1
        if c in ')>': d-=1
        if c==',' and d==0: n+=1
    return 0 if s.strip() in('','void') else n
for r in sorted((r for f in glob.glob('/tmp/dk?.jsonl') for r in map(json.loads,open(f))),key=lambda r:(r[3],r[1])):
    v,sz,D,c=r
    if not lo<=c<=hi or v in seen: continue
    seen.add(v); va='0x'+v.zfill(16)
    if (F.get(va) or {}).get('state') in('middleware','protected','missing') or any(os.path.exists(f'queue/{q}/{v}') for q in('matched','submitted')) or os.path.exists(f'queue/claimed/{v}.json'): continue
    try: s=open(f'queue/attempted/{v}/best.cpp').read()
    except OSError: continue
    hits=[]; cs=set(CG['callees'].get(va,[])); depth_cls=[]
    for m in re.finditer(r'^([^\n]*?)\b(~?\w+)\(([^;\n]*)\)\s*(const|noexcept|override)*\s*;\s*//\s*(0x[0-9A-Fa-f]+)',s,re.M):
        t='0x%016X'%int(m[5],16)
        if t not in cs or t not in F or '...' in m[3]: continue
        n=split(m[3]); ret=m[1].strip()
        member=m[1][:1] in' \t'          # may have this
        rd=0
        for p in range(3,-1,-1):
            try:
                if reads_def(t,p): rd=p+1; break
            except Exception: pass
        rb=re.sub(r'\b(static|extern|inline|"C"|\[\[noreturn\]\]|virtual|__declspec\(\w+\))\s*','',ret).strip()
        byval=1 if rb and not rb.endswith(('*','&')) and not re.fullmatch(r'(unsigned |signed )?(void|bool|int|char|short|float|double|long|long long|unsigned|size_t|\w*U?INT\w*|u?int\w*_t|DWORD|\w*BOOL)',rb) else 0
        if rd>n+byval+(1 if member else 0): hits.append((m[5][-9:],'declares',n,'+ret' if byval else '','reads',rd,F[t].get('size')))
    if hits: print(v,sz,c,hits,flush=True)
