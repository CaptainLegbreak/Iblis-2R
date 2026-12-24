import sys,itertools,random,time; sys.path[:0]=['/home/claude/iblis-2r/contrib/permute']; import os; os.chdir('/home/claude/iblis-2r'); import steps, multiprocessing as mp
VA=sys.argv[1]
exec(open('/home/claude/s/pd_%s.py'%VA).read())   # S (template with @K@), AX={K:[..]}
KS=list(AX)
def mk(c):
    s=S
    for _ in range(3):
        for k,i in zip(KS,c): s=s.replace('@%s@'%k,AX[k][i])
    return s
def ev(b): return steps.ev(VA,b)
if __name__=='__main__':
    T_=int(sys.argv[2]); random.seed(int(sys.argv[3]) if len(sys.argv)>3 else 1); D=[len(AX[k]) for k in KS]; seen={}; t0=time.time(); src={}
    n=1
    for d in D: n*=d
    with mp.Pool(int(os.environ.get('JOBS','3'))) as P:
        def run(cs):
            cs=[c for c in dict.fromkeys(cs) if c not in seen]
            for r in P.imap_unordered(ev,[[(str(c),mk(c)) for c in cs[i:i+20]] for i in range(0,len(cs),20)]):
                for x in r or []:
                    k=tuple(int(v) for v in x[1].strip('()').split(',') if v.strip()); seen[k]=x[0]
        run([tuple(0 for _ in D)]); print('base',seen,'combos',n,flush=True)
        run([tuple(random.randrange(d) for d in D) for _ in range(min(n,300))]); done=set()
        while time.time()-t0<T_ and seen:
            L=[(v,random.random(),k) for k,v in seen.items() if k not in done]
            if not L: break
            c=min(L)[2]; done.add(c)
            nb=[c[:i]+(v,)+c[i+1:] for i in range(len(D)) for v in range(D[i])]
            for _ in range(20):
                q=list(c)
                for i in random.sample(range(len(D)),min(2,len(D))): q[i]=random.randrange(D[i])
                nb.append(tuple(q))
            run(nb)
            if min(seen.values())==0: print('MATCH'); break
    R=sorted((v,k) for k,v in seen.items()); print(len(R),'tried; best:')
    for v,k in R[:4]: print(v,{a:b for a,b in zip(KS,k) if len(AX[a])>1})
    for i,k in enumerate(KS):
        m={}
        for v,c in R: m.setdefault(c[i],v)
        print(' ',k,[m.get(j) for j in range(D[i])])
    open('/home/claude/new/%s.cpp'%VA,'w').write(mk(R[0][1]))
