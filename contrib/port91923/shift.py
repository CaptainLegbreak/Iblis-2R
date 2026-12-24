"""shift.py OUT LIST: sources whose only difference is a number (a member's offset, a size): try the edits that turn the old numbers into the new ones"""
import sys,os,re,pickle,difflib,collections,json,time; sys.path.insert(0,os.getcwd()+'/tools'); P='/home/claude/work311/port/'; sys.path.insert(0,P)
from common import *
import match,capstone,pmap
from multiprocessing import Pool
G={}
def init():
    to,near,M,amb,v=pickle.load(open(P+'map.pkl','rb')); inv={b:a for a,b in to.items()}; inv.update({q[0]:a for a,q in near.items()})
    G.update(inv=inv,IMG=Image(settings()['image']),cs=capstone.Cs(3,8)); G['a'],G['FA'],_=pmap.load('/mnt/user-data/uploads/Downloads/d2r95032-filled.pe','/home/claude/iblis-dev/build/functions.json'); G['b'],G['FB'],_=pmap.load(settings()['image'],ROOT+'/build/functions.json')
N=re.compile(r'(?<![\w])(0x[0-9a-f]+|\d+)(?![\w])')
def consts(v):
    b=int(v,16)-BASE; a=G['inv'][b]
    def L(im,s,n):
        r=[]
        for _,_,m,o in G['cs'].disasm_lite(im[s:s+n],s):
            if m[0]=='j' or m=='call' or 'rip' in o: r.append((m,())); continue
            r.append((m+' '+N.sub('#',o),tuple(int(x,0) for x in N.findall(o))))
        return r
    x,y=L(G['a'],a,G['FA'][a][0]),L(G['b'],b,G['FB'][b][0]); d=collections.Counter()
    for i,j,l in difflib.SequenceMatcher(None,[q[0] for q in x],[q[0] for q in y],autojunk=False).get_matching_blocks():
        for k in range(l):
            for p,q in zip(x[i+k][1],y[j+k][1]):
                if p!=q: d[p,q]+=1
    return [k for k,_ in d.most_common(12)]
def judge(v,t):
    d=os.path.join(ROOT,'work/_shift',v); os.makedirs(d,exist_ok=True); p=d+'/candidate.cpp'; open(p,'w',encoding='utf-8',errors='surrogateescape').write(t)
    try: r=match.run(va_key(v),p,G['IMG'],log=False)
    except SystemExit as e: return 1e9,'EXIT',''
    except Exception as e: return 1e9,'ERROR',''
    w=' '.join(r.get('problems') or ['']); s=r['status']
    if s in('EQUAL','INCONSISTENT'): return 0,s,w
    if s!='DIFF': return 1e8,s,w
    best=1e6
    for m in re.finditer(r'(\d+) byte\(s\) differ',w): best=min(best,int(m.group(1)))
    if best==1e6:
        for m in re.finditer(r'ours is (\d+) bytes, the original is (\d+)',w): best=min(best,1000+10*abs(int(m.group(1))-int(m.group(2))))
    return best,s,w
LIT=re.compile(r'0[xX][0-9A-Fa-f]+|(?<![\w.])\d+(?![\w.])')
def code_spans(t):
    out=[]; 
    for m in re.finditer(r'//[^\n]*|"(?:[^"\\\n]|\\.)*"|0[xX][0-9A-Fa-f]+[uUlL]*(?![\w])|(?<![\w.])\d+[uUlL]*(?![\w.])',t):
        s=m.group(0)
        if s[0] in '/"': continue
        k=re.match(r'0[xX][0-9A-Fa-f]+|\d+',s).group(0); out.append((m.start(),m.start()+len(k),int(k,0)))
    return out
def put(t,edits):
    for a,b,n in sorted(edits,reverse=True): t=t[:a]+('0x%X'%n if t[a:a+2].lower()=='0x' or n>64 else str(n))+t[b:]
    return t
def cands(t,ch):
    sp=code_spans(t); seen=set()
    def out(e):
        e=tuple(e)
        if e and e not in seen and all(n>0 for _,_,n in e): seen.add(e); return [e]
        return []
    pads=[(a,b,n) for a,b,n in sp if re.search(r'\[\s*$',t[:a]) and t[b:b+1].strip() in(']','-','')]
    exact=[(a,b,q) for a,b,n in sp for p,q in ch if n==p]
    r=out(exact)
    for p,q in ch:
        r+=out([(a,b,q) for a,b,n in sp if n==p])
        # the pad right before the member whose comment gives its offset
        for m in re.finditer(r'//[^\n]*?(?:0x|\+0x)0*%X\b'%p,t,re.I):
            pr=[x for x in pads if x[0]<m.start()]
            if pr:
                a,b,n=pr[-1]; r+=out([(a,b,n+q-p)])
                for a,b,n in pr[-3:-1]: r+=out([(a,b,n+q-p)])
    for D in dict.fromkeys(q-p for p,q in ch):
        if abs(D)>0x2000: continue
        for a,b,n in sorted(pads,key=lambda x:-x[2]):
            if n>=abs(D) or D>0: r+=out([(a,b,n+D)])
    return r[:14]
def one(v):
    src=os.path.join(ROOT,'queue/matched',v,'candidate.cpp'); t=open(src,encoding='utf-8',errors='surrogateescape').read()
    try: ch=consts(v)
    except Exception as e: return v,'SKIP','no pair','',''
    base,s,w=judge(v,t); n0=base; t0=time.time(); steps=0
    if not ch or base>=1e8 or 1160<=base<1e6: return v,s if base else s,'nochange',str(len(ch)),w[:160]
    while base and steps<8 and time.time()-t0<40:
        for e in cands(t,ch):
            t2=put(t,e); x,s2,w2=judge(v,t2)
            if x<base: t,base,s,w=t2,x,s2,w2; break
            if time.time()-t0>40: break
        else: break
        steps+=1
    if base==0 and steps:
        t=t.rstrip('\n')+'\n'; open(src,'w',encoding='utf-8',errors='surrogateescape').write(t)
    return v,s,'solved%d'%steps if base==0 else 'open %g->%g'%(n0,base),str(ch[:4]),w[:160]
if __name__=='__main__':
    out=sys.argv[1]; L=[x.strip() for x in open(sys.argv[2])]; done={l.split(' ',1)[0] for l in open(out)} if os.path.exists(out) else set(); L=[v for v in L if v not in done]; print(len(L),flush=True)
    with Pool(int(os.environ.get('J','3')),init) as p, open(out,'a') as f:
        for r in p.imap_unordered(one,L): f.write(' '.join(r).replace('\n',' ')+'\n'); f.flush()
