import json,sys,bisect,collections
sys.path.insert(0,'/root/scripts'); import scanmem as M
D=M.data;B=0x140000000; J=json.load(open('build/functions.json')); L=sorted([(int(e[0],16),e[1],e[2]) for e in J['functions']]+[(int(e[0],16),e[1],'fragment of '+e[2]) for e in J['fragments']]); A=[x[0] for x in L]
R={int(k,16):v for k,v in json.load(open('/root/sweep/gapfn.json')).items()}; G=json.load(open('/root/sweep/gaps.json')); gs=[g[0] for g in G]
cache={}
def insn(site):
    i=bisect.bisect_right(A,site)-1; a,l,s=L[i]
    if not a<=site<a+l: return None
    if a not in cache: cache[a]={x.address for x in M.md.disasm(D[M.off(a-B):M.off(a-B)+l],a)}
    return (a,s) if site in cache[a] else False
ok={}
for a,r in R.items():
    k=[]
    for x in r:
        t,s=x.split(); s=int(s,16)
        if t=='ptr': k.append(('ptr',None))
        else:
            q=insn(s)
            if q: k.append((t,q))
    if k: ok[a]=k
# end of each: next start in the gap, or gap end; trim padding
st=sorted(ok); out=[]
for i,a in enumerate(st):
    g=G[bisect.bisect_right(gs,a)-1]; e=min([g[0]+g[1]]+[b for b in st if b>a][:1]); c=D[M.off(a-B):M.off(a-B)+e-a].rstrip(b'\xcc\x90'); out.append((a,len(c),ok[a]))
def cls(a,n):
    c=D[M.off(a-B):M.off(a-B)+n]; ins=list(M.md.disasm(c,a)); m=[x.mnemonic for x in ins]
    if n<=14 and m[-1:]==['jmp']: return 'jump thunk'
    return 'code'
F={a:s for a,l,s in L}; T=json.load(open('/root/sweep/tree.json')); done={int(v,16) for t in T for v in(t['fv'] or [])}
c=collections.Counter(); rows=[]
for a,n,k in out:
    lib={q[1] for t,q in k if q}; allib=bool(lib) and lib<= {'middleware','protected'} and not any(t=='ptr' for t,q in k)
    st_='recorded with another unit' if a in done else 'called only by library code' if allib else cls(a,n); c[st_]+=1; rows.append((a,n,st_,k[0][0]+(' %X'%k[0][1][0] if k[0][1] else ''),len(k)))
print(len(out),c, collections.Counter()); print('bytes of code class',sum(n for a,n,s,_,_ in rows if s=='code')); 
for r in [r for r in rows if r[2]=='code'][:200]: print('%X %d %s x%d'%(r[0],r[1],r[3],r[4]),end='; ')
json.dump(rows,open('/root/sweep/gaprows.json','w'))
