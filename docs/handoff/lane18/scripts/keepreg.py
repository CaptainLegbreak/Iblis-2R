"""keepreg.py lo hi : near misses whose image keeps a value in rcx, rdx, r8 to r11 across a direct call; prints the callees and whether their source is matched"""
import sys; A_=sys.argv[:]; sys.argv=['x']; exec(open('/home/claude/scripts/argcheck.py').read().split("if __name__=='__main__'")[0])
VOL=set()
G={'rcx':('rcx','ecx','cx','cl'),'rdx':('rdx','edx','dx','dl'),'r8':('r8','r8d','r8w','r8b'),'r9':('r9','r9d','r9w','r9b'),'r10':('r10','r10d','r10w','r10b'),'r11':('r11','r11d','r11w','r11b')}
def rw(i,g):
    r,w=i.regs_access(); r={i.reg_name(x) for x in r}; w={i.reg_name(x) for x in w}
    zero=i.mnemonic in('xor','sub') and len(i.operands)==2 and i.op_str.split(', ')[0]==i.op_str.split(', ')[-1]
    return (not zero and bool(r&set(G[g]))), bool(w&set(G[g]))
def kept(v):
    L=dis(v); at={i.address:k for k,i in enumerate(L)}; out={}
    for k,i in enumerate(L):
        if i.mnemonic!='call' or not i.op_str.startswith('0x'): continue
        for g in G:
            todo=[k+1]; seen=set()
            while todo:
                q=todo.pop()
                if q in seen or q>=len(L): continue
                seen.add(q); j=L[q]
                if j.group(capstone.CS_GRP_CALL) or j.group(capstone.CS_GRP_RET): continue
                if j.group(capstone.CS_GRP_JUMP):
                    if j.op_str.startswith('0x') and int(j.op_str,16) in at: todo.append(at[int(j.op_str,16)])
                    if j.mnemonic!='jmp': todo.append(q+1)
                    continue
                r,w=rw(j,g)
                if r: out.setdefault('0x%016X'%int(i.op_str,16),set()).add(g); break
                if not w: todo.append(q+1)
    return out
if len(A_)>2:
    lo,hi=int(A_[1]),int(A_[2]); seen=set()
    for r in sorted((r for f in glob.glob('/tmp/dk?.jsonl') for r in map(json.loads,open(f))),key=lambda r:(r[3],r[1])):
        v,sz,D,c=r
        if not lo<=c<=hi or v in seen: continue
        seen.add(v); va='0x'+v.zfill(16)
        if (F.get(va) or {}).get('state') in('middleware','protected','missing') or any(os.path.exists(f'queue/{q}/{v}') for q in('matched','submitted')) or os.path.exists(f'queue/claimed/{v}.json'): continue
        K=kept(va)
        if K:
            s=open(f'queue/attempted/{v}/best.cpp').read() if os.path.exists(f'queue/attempted/{v}/best.cpp') else ''
            print(v,sz,c,[(t[-9:],sorted(g),F.get(t,{}).get('size'),F.get(t,{}).get('state'),'M' if os.path.exists('queue/matched/%s/candidate.cpp'%t[2:].lstrip('0')) or F.get(t,{}).get('state')=='matched' else 'A' if os.path.exists('queue/attempted/%s/best.cpp'%t[2:].lstrip('0')) else '-', 'in unit' if re.search(r'//\s*0x0*'+t[-9:]+r'\s*\n[^\n;]*\n?\{',s) else '') for t,g in K.items()],flush=True)
