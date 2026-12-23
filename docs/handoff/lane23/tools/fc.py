# fc.py VA template : steepest search from the first choices, all single changes, then the best ones together; state kept in /tmp/fc_VA.json
# env T=seconds, RESET=1, P=probability of a random double change round
import sys,json,os,re,random,time
os.environ['N']='0'; T=float(os.environ.get('T','50'))
va=sys.argv[1]; src=sys.argv[2]
sv=sys.argv; sys.argv=['fv.py',va,'/dev/stdin','1']
code=open('/home/claude/l15/fv.py').read().split("if os.environ.get('HC')")[0].replace("open(sys.argv[2]).read()","open(%r).read()"%src).replace("lim=float(os.environ.get('T','55'))","lim=T")
exec(code)
import hashlib
st='/tmp/fc_%s.json'%va; h=hashlib.md5(t.encode()).hexdigest()
D=json.load(open(st)) if os.path.exists(st) and not os.environ.get('RESET') else {}
if D.get('h')!=h: D=dict(h=h,cur=[0]*len(alts),memo={})
memo=D['memo']; cur=tuple(D['cur']); key=lambda c:'_'.join(map(str,c))
rnd=random.Random(time.time())
with ThreadPoolExecutor(4) as ex:
    def score(cs):
        todo=[c for c in dict.fromkeys(cs) if key(c) not in memo]
        for c,r in zip(todo,ex.map(one,todo)):
            if r: memo[key(c)]=[r[0],r[2]]
        return [(memo[key(c)][0],c) for c in cs if key(c) in memo]
    score([cur]); q=memo[key(cur)][0]; print('start %.4f %s'%tuple(memo[key(cur)]))
    while time.time()-t0<lim and q<0.99999:
        S=[(i,k) for i,a in enumerate(alts) for k in range(len(a)) if k!=cur[i]]; rnd.shuffle(S)
        def ap(c,ch):
            c=list(c)
            for i,k in ch: c[i]=k
            return tuple(c)
        z=dict((c,v) for v,c in score([ap(cur,[x]) for x in S]))
        good=sorted([(z[ap(cur,[x])],x) for x in S if ap(cur,[x]) in z and z[ap(cur,[x])]>q+1e-9],reverse=True)
        cand=[]
        if good:
            for m in range(1,min(9,len(good)+1)): cand.append(ap(cur,[x for _,x in good[:m]]))
        else:
            eq=[x for x in S if ap(cur,[x]) in z and abs(z[ap(cur,[x])]-q)<.004]
            if len(eq)<2: break
            cand=[ap(cur,rnd.sample(eq,rnd.choice([2,2,3]))) for _ in range(60)]
        r=score(cand)
        if r and max(r)[0]>=q-1e-9: 
            b=max(r); 
            if b[0]>q+1e-9: print('%.4f %s %s'%(b[0],memo[key(b[1])][1],[(i,x) for i,(x,y) in enumerate(zip(b[1],cur)) if x!=y])); q,cur=b
D['cur']=list(cur); json.dump(D,open(st,'w')); print('best %.4f %s'%(q,memo[key(cur)][1]),{i:x for i,x in enumerate(cur) if x})
k=key(cur); print('/tmp/fv/%X/v%s.cpp'%(va,k)); os.system('cp /tmp/fv/%X/v%s.cpp /tmp/best_%s.cpp'%(va,k,sv[1]))
