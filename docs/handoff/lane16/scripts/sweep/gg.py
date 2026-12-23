import sys,bisect,json
sys.path.insert(0,'/root/sweep'); import xref as X, capstone,pickle
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); md.skipdata=True
add=dict(json.load(open('/root/sweep/add.json')))
S=sorted([(l[0],l[1],l[2]) for l in X.L]+[(a,n,'add') for a,n in add.items()]); A=[s[0] for s in S]
R=pickle.load(open('/root/sweep/x.pkl','rb'))
for t in (0x140ED1620,0x140ED2090,0x140ED4320,0x140ED5AF0,0x140ED5CD0):
    v=[x for x in R if x[0]==t]; print('%X'%t,[('%s %X %X %s'%(x[1],x[2],x[3] or 0,x[4])) for x in v][:6])
for g in(0x140EB95CC,0x140EBAB69,0x140ED14A4,0x140EBF1AF):
    i=bisect.bisect_right(A,g); print('gap %X prev %X+%d=%X %s next %X'%(g,S[i-1][0],S[i-1][1],S[i-1][0]+S[i-1][1],S[i-1][2],S[i][0]))
    s=S[i-1][0]+S[i-1][1]; print(X.D[X.off(s-X.B):X.off(s-X.B)+min(64,S[i][0]-s)].hex()); 
    for q in list(md.disasm_lite(X.D[X.off(s-X.B)-24:X.off(s-X.B)+40],s-24))[:14]: print('  %X %s %s'%(q[0],q[2],q[3]))
