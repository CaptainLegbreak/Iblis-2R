# dzp.py LIST OUT : arguments the image drops (table) passed as 0/nullptr in place of the value -> work/VA/dzp.cpp
import sys,re,os,json
MY=sys.argv; sys.argv=MY[:1]; sys.path.insert(0,'/root/s/perm')
from evalf import *
from concurrent.futures import ProcessPoolExecutor
T_=json.load(open(R+'/build/ltcg_dropped_args.json')); T_=T_.get('callees',T_)
D={k[-9:].upper():v['dropped'] for k,v in T_.items() if isinstance(v,dict) and 'dropped' in v}
def spans(t,j):
    A=[];d=0;st=j;i=j
    while i<len(t):
        c=t[i]
        if c in '([{': d+=1
        elif c in ')]}':
            if d==0: A.append((st,i)); return A,i
            d-=1
        elif c==',' and d==0: A.append((st,i)); st=i+1
        i+=1
def one(v):
    try:
        B=[(n,open(q,errors='replace').read()) for n,q in [('best',R+'/queue/attempted/%s/best.cpp'%v)]+[(x,R+'/work/%s/%s.cpp'%(v,x)) for x in('cl','lv','ex','ip')] if os.path.exists(q)]
        V={}
        for n,s in B:
            E=[]
            for d in re.finditer(r'\b(\w+)\s*\([^;{}]*\)\s*(?:noexcept)?\s*;[^\n]*?//[^\n]*?0x0*([0-9A-Fa-f]{9})\b',s):
                a=d[2].upper()
                if a not in D: continue
                pr=spans(s,s.index('(',d.start(1))+1)[0]
                for u in re.finditer(r'(?<![\w:.>])%s\s*\('%d[1],s):
                    if u.start()<d.end() and u.start()>=d.start(): continue
                    A,_=spans(s,u.end())
                    for i in D[a]:
                        if i<len(A) and i<len(pr) and '...' not in s[pr[i][0]:pr[i][1]]:
                            p=s[pr[i][0]:pr[i][1]]; x=s[A[i][0]:A[i][1]].strip()
                            E.append((A[i][0],A[i][1],x,p))
            if not E: continue
            V.setdefault(s,n+':-')
            def ap(L):
                z=s
                for a,b,r in sorted(L,reverse=True): z=z[:a]+r+z[b:]
                return z
            fm=[m for m in re.finditer(r'//\s*0x0*(%s)\b[^\n]*\n(?:\s*//[^\n]*\n)*[^\n;{}]*?\(([^;{}]*)\)[^;{}]*\{'%v,s)]
            P=[]
            if fm:
                P=[re.search(r'(\w+)\s*$',x.strip()) for x in fm[-1][2].split(',')]; P=[x[1] for x in P if x and x[1] not in('void','int')]
                if '::' in fm[-1][0].split('(')[0]: P.append('this')
            P=['0']+P
            for c in P:
                L=[]
                for a,b,x,p in E:
                    t=p.strip(); t=re.sub(r'\b\w+$','',t).strip() if re.search(r'[\s*&]\w+$',t) and not re.fullmatch(r'(?:const |unsigned )*\w+',t) else t
                    L.append((a,b,(' nullptr' if '*' in p else ' 0') if c=='0' else '(%s)(%s)'%(t,c)))
                V.setdefault(ap(L),n+':'+c)
                if 1<len(L)<7:
                    for k,e in enumerate(L): V.setdefault(ap([e]),n+':%s@%d'%(c,k))
        if not V: return v,None
        K=list(V); r=ev(v,K); k=min(range(len(r)),key=lambda q:r[q]); b=min(r[i] for i,x in enumerate(K) if V[x].endswith(':-'))
        if r[k]<b: open(R+'/work/%s/dzp.cpp'%v,'w').write(K[k]) if os.path.isdir(R+'/work/'+v) else (os.makedirs(R+'/work/'+v),open(R+'/work/%s/dzp.cpp'%v,'w').write(K[k]))
        return v,b,r[k],V[K[k]],len(K)
    except Exception as e: return v,'ERR',repr(e)[:80]
if __name__=='__main__':
    L=open(MY[1]).read().split(); O=open(MY[2],'w')
    with ProcessPoolExecutor(4) as ex:
        for r in ex.map(one,L):
            if r[1] is None: continue
            print(*r,file=O,flush=True)
    print('done',file=O,flush=True)
