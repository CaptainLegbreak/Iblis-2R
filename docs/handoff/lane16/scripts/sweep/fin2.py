import sys,bisect,json,pickle,collections
sys.path.insert(0,'/root/sweep'); import xref as X, capstone
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); md.skipdata=True
add=dict(json.load(open('/root/sweep/add.json')))
S=sorted([(l[0],l[1],l[2]) for l in X.L if l[0] not in(0x1400712f1,0x1400ed7b7)]+[(a,n,'add') for a,n in add.items()]); A=[s[0] for s in S]
def own(a):
    i=bisect.bisect_right(A,a)-1; return S[i] if a<S[i][0]+S[i][1] else None
R=pickle.load(open('/root/sweep/x.pkl','rb')); by=collections.defaultdict(list)
for x in R: by[x[0]].append(x)
c=collections.Counter()
P=json.load(open('/home/claude/iblis-2r/build/protected.json')) if 0 else None
for a,n in sorted(add.items()):
    o=[own(x[2]) for x in by[a] if x[1] in('call','jmp')]; k=sorted({q[2] if q else 'NONE' for q in o}); c[tuple(k)]+=1
    if not any(q for q in o) or all(q and q[2] in('protected','middleware','f') for q in o): print('CHECK %X'%a,k)
    i=bisect.bisect_right(A,a); e=a+n; nx=S[i][0]; gap=X.D[X.off(e-X.B):X.off(e-X.B)+min(nx-e,16)]
    if gap.strip(b'\xcc'): print('tail %X+%d next %X %s'%(a,n,nx,gap.hex()))
    pv=S[i-2]; g=X.D[X.off(pv[0]+pv[1]-X.B):X.off(a-X.B)]
    if g.strip(b'\xcc'): print('head %X prev %X+%d %s %d nonpad'%(a,pv[0],pv[1],pv[2],len(g)))
    # bad opcodes / decode
    if any(q[2] in('.byte','int3','hlt') for q in md.disasm_lite(X.D[X.off(a-X.B):X.off(a-X.B)+n],a)): print('odd decode %X'%a)
print(c)
