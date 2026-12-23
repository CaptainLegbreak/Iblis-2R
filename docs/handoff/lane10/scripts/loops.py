# loops.py VA src.cpp SECS JOBS [MAXK]: put steering loops at random statement boundaries ("@L" marks in the source, or after every line that ends in ; or { inside a body), smooth judge
import sys,os,re,random,time,json,multiprocessing as mp
R='/home/claude/iblis-2r/'; os.chdir(R); sys.path[:0]=[R+'contrib/permute']
import steps
LO=['for (int nOnce@ = 1; nOnce@; --nOnce@) {}','for (int nTwice@ = 0; nTwice@ < 2; ++nTwice@) {}','for (int nNone@ = 0; nNone@ < 0; ++nNone@) {}','for (int nFour@ = 0; nFour@ < 4; ++nFour@) {}']
def job(a):
    va,srcs,secs,seed,K=a; rnd=random.Random(seed); t0=time.time(); best=(1e9,None); cur=(1e9,None); n=0
    P=[[m.end() for m in re.finditer(r'@L\n',s)] for s in srcs]; seen=set()
    while time.time()-t0<secs and best[0]>0:
        its=[]
        for _ in range(60):
            if len(its)>=20: break
            if cur[1] and rnd.random()<0.7:
                i,ch=cur[1]; ch=dict(ch)
                for _ in range(rnd.choice((1,1,2))):
                    if ch and rnd.random()<0.4: ch.pop(rnd.choice(list(ch)))
                    else: ch[rnd.randrange(len(P[i]))]=rnd.randrange(len(LO))
            else:
                i=rnd.randrange(len(srcs)); ch={rnd.randrange(len(P[i])):rnd.randrange(len(LO)) for _ in range(rnd.randint(0,K))}
            if len(ch)>K: continue
            key=(i,tuple(sorted(ch.items())))
            if key in seen: continue
            seen.add(key); s=srcs[i]
            for p,(k) in sorted(ch.items(),reverse=True):
                q=P[i][p]; s=s[:q]+LO[k].replace('@',str(p))+'\n'+s[q:]
            its.append((json.dumps([i,sorted(ch.items())]),s.replace('@L','')))
        if not its: break
        r=steps.ev(va,its); n+=len(its)
        if not r: continue
        r.sort(key=lambda x:(x[0],rnd.random())); x=r[0]; i,c=json.loads(x[1])
        if x[0]<=cur[0] or rnd.random()<.05: cur=(x[0],(i,dict(c)))
        if x[0]<best[0]:
            best=(x[0],x[2]); print(seed,int(time.time()-t0),n,x[0],x[1],flush=True); open(f'/tmp/lo_{va}_{seed}.cpp','w').write(x[2])
    return best[0]
if __name__=='__main__':
    va,f,secs,jobs=sys.argv[1:5]; K=int(sys.argv[5]) if len(sys.argv)>5 else 4
    srcs=open(f).read().split('//====\n')
    with mp.Pool(int(jobs)) as p: print(p.map(job,[(va,srcs,int(secs),s,K) for s in range(int(jobs))],1))
