# group open target guard functions by masked shape similarity
import pickle,sys,re,difflib,collections
sys.argv=['x']; sys.path.insert(0,'/home/claude/v'); import famgen as G
o=pickle.load(open('/home/claude/v/guardopen.pkl','rb'))
def L(va):
    s=G.img[G.off(va):G.off(va)+G.F[va]]; r=[]
    for i in G.md.disasm(s,va):
        t=re.sub(r'\[rip [+-] 0x[0-9a-f]+\]','[rip]',i.op_str); t=re.sub(r'0x[0-9a-f]+|\b\d+\b','N',t); r.append(i.mnemonic+' '+t)
    return r
A={x:L(x) for x in o if G.F[x]<6000}
S={x:collections.Counter(v) for x,v in A.items()}
def sim(a,b): 
    return 2*sum((S[a]&S[b]).values())/(len(A[a])+len(A[b]))
done=set()
for x in o:
    if x in done or x not in A: continue
    g=[y for y in A if y not in done and abs(len(A[x])-len(A[y]))<0.15*len(A[x]) and sim(x,y)>0.88]
    g=[y for y in g if y==x or difflib.SequenceMatcher(None,A[x],A[y],autojunk=False).ratio()>0.85]
    if len(g)>1: done|=set(g); print(len(g),sum(G.F[y] for y in g),['%X:%d'%(y,G.F[y]) for y in g][:14])
