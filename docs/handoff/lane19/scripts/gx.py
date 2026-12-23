# gx.py VA spec.py [n] : spec has HEAD (once), BODY with @name@ holes whose function is Do(...), AX={name:[alts]}, optional LIMIT, KEEP(combo dict)->bool.
# Every combination goes into its own namespace of one unit (split over 4 units), ranked against the original with gcmp's rules.
import sys,itertools,random,subprocess,os,re
va,spec=sys.argv[1],sys.argv[2]; n=int(sys.argv[3]) if len(sys.argv)>3 else 6
g={}; exec(open(spec).read(),g); AX=g['AX']; ks=list(AX)
C=list(itertools.product(*[range(len(AX[k])) for k in ks])); K=g.get('KEEP')
if K: C=[c for c in C if K(dict(zip(ks,c)))]
tot=len(C); lim=g.get('LIMIT',2400)
if len(C)>lim: random.seed(g.get('SEED',1)); C=random.sample(C,lim)
def body(c):
    s=g['BODY']
    for _ in range(3):
        for k,i in zip(ks,c): s=s.replace('@%s@'%k,AX[k][i])
    return s
d='/tmp/gx_%s'%va; os.makedirs(d,exist_ok=True); P=[]
for w in range(4):
    f='%s/u%d.cpp'%(d,w); open(f,'w').write(g['HEAD']+'\n'+'\n'.join('namespace n%s {\n%s\n}'%('_'.join(map(str,c)),body(c)) for c in C[w::4]))
    e=dict(os.environ); e.pop('TMPDIR',None); P.append(subprocess.Popen([sys.executable,'/home/claude/s/gcmp.py',f,va,'400000','Do@'],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True,env=e))
R=[];err=[]
for p in P:
    o=p.communicate()[0]; ok=False
    for l in o.splitlines():
        m=re.match(r'(\d+) (\d+) \?Do@n([\d_]+)@\S*(.*)',l)
        if m: R.append((int(m[1]),int(m[2]),m[3],m[4].strip())); ok=True
        elif l.startswith('original'): H=l; ok=True
    if not ok: err.append(o[-900:])
if err: print('ERR',err[0])
if not R: sys.exit()
O=int(H.split()[1]); N=int(H.split()[3]); print(H,'| combos',tot,'tried',len(R))
R.sort(key=lambda r:(-(r[3]!=''),-r[0],abs(r[1]-O)))
for r in R[:n]:
    c=list(map(int,r[2].split('_'))); print('%d/%d %dB %s %s'%(r[0],N,r[1],' '.join('%s%d'%(k,i) for k,i in zip(ks,c)),r[3]))
# main effects: best score per alternative
print('best per alternative:',' | '.join('%s '%k+' '.join('%s'%max([r[0] for r in R if int(r[2].split('_')[j])==i] or [0]) for i in range(len(AX[k]))) for j,k in enumerate(ks) if len(AX[k])>1))
b=R[0]; c=tuple(map(int,b[2].split('_'))); open(d+'/best.cpp','w').write(g['HEAD']+'\n'+body(c)); print('best source',d+'/best.cpp')
for w in range(4):
    if c in C[w::4]:
        o=subprocess.run([sys.executable,'/home/claude/s/gcmp.py','%s/u%d.cpp'%(d,w),va,'0','Do@'],capture_output=True,text=True,env=dict(os.environ,SHOW='Do@n'+b[2]+'@')).stdout; print(o[-2600:])
