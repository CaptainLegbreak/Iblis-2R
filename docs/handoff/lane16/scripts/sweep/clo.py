import json,sys,bisect,collections
sys.path.insert(0,'/root/sweep'); import xref as X, capstone
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); md.skipdata=True
add=dict(json.load(open('/root/sweep/add.json'))); r={x[0]:x for x in json.load(open('/root/sweep/newfn.json'))}
S=sorted([(l[0],l[1]) for l in X.L]+list(add.items())); A=[s[0] for s in S]
def own(a):
    i=bisect.bisect_right(A,a)-1; return S[i][0] if S[i][0]<=a<S[i][0]+S[i][1] else None
for a in add:
    o=[own(int(x[1],16)) for x in r[a][5]]
    if not any(o): print('no owner %X'%a, r[a][5][:3])
print('own-only-added',sum(all((own(int(x[1],16)) in add) or own(int(x[1],16)) is None for x in r[a][5]) for a in add))
new=collections.defaultdict(list)
for a,n in add.items():
    for q in md.disasm_lite(X.D[X.off(a-X.B):X.off(a-X.B)+n],a):
        if (q[2]=='call' or q[2][0]=='j') and q[3].startswith('0x'):
            t=int(q[3],16)
            if not a<=t<a+n and t not in A: new[t].append('%X %s in %s'%(q[0],q[2],own(t) and hex(own(t))))
            elif not a<=t<a+n and own(t)!=t: print('mid',hex(t),hex(a))
print({hex(k):v for k,v in new.items()})
p=collections.Counter()
for l in X.L:
    if l[1] in(5,9,8) and l[2]!='f':
        b=X.D[X.off(l[0]-X.B):X.off(l[0]-X.B)+l[1]]
        if b[0]==0xe9: p['jmp5 '+l[2]]+=1
        if b[:3]==b'\x48\x8b\x01' and b[3]==0xff: p['vcall '+l[2]]+=1
print(p)
