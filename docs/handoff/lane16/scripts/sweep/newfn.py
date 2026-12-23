import json,sys,bisect,collections,pickle
sys.path.insert(0,'/root/sweep'); import xref as X, capstone
from capstone import x86
D=X.D;B=X.B; L=X.L; A=[l[0] for l in L]; G=X.G; gs=X.gs
R=pickle.load(open('/root/sweep/x.pkl','rb')); by=collections.defaultdict(list)
for t,m,ad,fn,s in R: by[t].append((m,ad,fn,s))
rd=lambda a,n:D[X.off(a-B):X.off(a-B)+n]
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); md.detail=True
def nxt(a):
    i=bisect.bisect_right(A,a); return A[i] if i<len(A) else B+0x15dbdc0
def end(t,limit):
    far=t;ind=False
    for ins in md.disasm(rd(t,min(limit-t,8192)),t):
        a=ins.address
        if ins.mnemonic.startswith('j') and ins.operands and ins.operands[0].type==x86.X86_OP_IMM and t<=ins.operands[0].imm<limit: far=max(far,ins.operands[0].imm)
        if ins.mnemonic in('ret','jmp') and a+ins.size>far:
            return a+ins.size-t, ins.mnemonic+(' reg' if ins.mnemonic=='jmp' and ins.operands[0].type!=x86.X86_OP_IMM else '')
        if ins.mnemonic in('int3','ud2','.byte'): return None,ins.mnemonic
    return None,'ran out'
acc={}; rej={}
work=sorted(t for t,v in by.items() if any(m in('call','jmp') and s!='gap' for m,_,_,s in v))
queue=list(work); seen=set()
while queue:
    t=queue.pop(0)
    if t in seen: continue
    seen.add(t); v=by[t]
    refs=[x for x in v if x[3]!='gap' or any(a<=x[1]<a+acc[a][0] for a in acc)]
    c=[x for x in v if x[0] not in('call','jmp','lea') and x[3]!='gap']
    if c: rej[t]=('conditional branch from %X: a piece of that function'%c[0][2],refs); continue
    pad=rd(t-1,1)[0]; lim=nxt(t); lim2=min([a for a in acc if a>t]+[lim]); n,why=end(t,lim)
    if n is None: rej[t]=('no proven end (%s)'%why,refs); continue
    if t%16 and not any(x[0]=='call' for x in refs) : 
        if n>14: rej[t]=('not aligned, only jumped to',refs); continue
    acc[t]=(n,why,pad,refs)
    # what it calls in the gaps itself
    for u,vs in by.items():
        if u not in seen and any(m in('call','jmp') and t<=ad<t+n and not t<=u<t+n for m,ad,_,s in vs): queue.append(u)
# overlaps
S=sorted(acc); bad=[(a,b) for a,b in zip(S,S[1:]) if a+acc[a][0]>b]
print('candidates',len(seen),'accepted',len(acc),'rejected',len(rej),'overlap',[(hex(a),hex(b)) for a,b in bad][:10])
st=lambda a: next((l[2] for l in [L[bisect.bisect_right(A,a)-1]]),'')
def lib(t):
    c={x[3] for x in acc[t][3] if x[3]!='gap'}; i=bisect.bisect_right(A,t)-1; nb=(L[i][2],L[min(i+1,len(L)-1)][2]); return c,nb
cc=collections.Counter(); rows=[]
for t in S:
    n,why,pad,refs=acc[t]; c,nb=lib(t); k='library callers' if c and c<={'middleware'} else 'protected callers' if c and c<={'protected','middleware'} else 'game'
    if k=='game' and set(nb)&{'middleware','protected'}: k='game?'+'/'.join(nb)
    cc[k]+=1; rows.append((t,n,why,hex(pad),k,[(x[0],'%X'%x[2],x[3]) for x in refs[:3]]))
print(cc); print('rejected',collections.Counter(r[0].split(' from')[0] for r in rej.values()))
for r in rows:
    if r[4]!='game' : print('%X %d %s %s %s %s'%r)
print([('%X'%t,r[0]) for t,r in sorted(rej.items())][:60])
print('ends',collections.Counter(r[2] for r in rows),'pads',collections.Counter(r[3] for r in rows)); print('game',sum(1 for r in rows if r[4]=='game'),sum(r[1] for r in rows if r[4]=='game'))
json.dump(rows,open('/root/sweep/newfn.json','w'))
