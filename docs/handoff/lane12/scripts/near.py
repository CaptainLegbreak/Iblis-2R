# near.py VA…: nearest solved functions (index cached in /root/near.pkl for the day)
import sys,os,pickle,collections,re,json,time; sys.path.insert(0,'/home/claude/iblis-2r/contrib'); A=sys.argv[1:]; sys.argv=[sys.argv[0]]
import lookalike as L
img=L.image(); md=L.Cs(L.CS_ARCH_X86,L.CS_MODE_64)
rip,num=re.compile(r'rip [+-] 0x[0-9a-f]+'),re.compile(r'^0x[0-9a-f]+$')
def lines(va,size):
    q=[]
    for _,_,m,o in md.disasm_lite(img.read(va-L.BASE,size),0):
        if 'rip' in o: o=rip.sub('G',o)
        elif m[0]=='j' or m=='call': o=num.sub('T',o)
        q.append(m+o)
    return q
F={'%X'%int(f[0],16):f[1] for f in json.load(open('build/functions.json'))['functions']}
P='/root/near.pkl'
if not os.path.exists(P) or time.time()-os.path.getmtime(P)>14400:
    solved=[x for d in('matched','submitted') for x in os.listdir('queue/'+d)]
    idx=collections.defaultdict(list)
    for s in solved:
        if s in F and 30<=F[s]<=3000:
            q=lines(int(s,16),F[s])
            for h in {hash(tuple(q[i:i+4])) for i in range(len(q)-3)}: idx[h].append(s)
    pickle.dump(dict(idx),open(P,'wb'))
idx=pickle.load(open(P,'rb'))
for v in A:
    q=lines(int(v,16),F[v]); k={hash(tuple(q[i:i+4])) for i in range(len(q)-3)}; c=collections.Counter()
    for h in k:
        z=idx.get(h,())
        if len(z)<400: c.update(z)
    print(v,F[v],[(s,round(n/len(k),2),F[s]) for s,n in c.most_common(5)])
