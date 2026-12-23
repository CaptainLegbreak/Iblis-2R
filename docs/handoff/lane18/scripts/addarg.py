"""addarg.py list out : for arity.py hits, adds the missing trailing arguments to the declaration and tries the caller's parameters, 0 and 1 for them"""
import sys,re,ast,os,json,itertools; sys.path.insert(0,'/root/s/perm'); os.chdir('/home/claude/iblis-2r')
from perm import evalb,Target,markers
sys.path.insert(0,'contrib'); A=sys.argv[:]; sys.argv=['x','140000000']; import callees as C
import multiprocessing as mp
def calls(s,name):
    for m in reversed(list(re.finditer(r'(?<![\w:])'+re.escape(name)+r'\(',s))):
        d=1;i=m.end()
        while d and i<len(s): d+={'(':1,')':-1}.get(s[i],0); i+=1
        yield m.start(),m.end(),i-1
def job(l):
    v,sz,c,r=l.split(' ',3); r=ast.literal_eval(r)
    if not os.path.exists(f'queue/attempted/{v}/best.cpp'): return v,None
    s=open(f'queue/attempted/{v}/best.cpp').read(); out=[]
    m=C.DEF(v).search(s)
    if not m: return v,None
    ps=[re.search(r'(\w+)\s*(?:\[\w*\])?$',re.sub(r'\s*=.*','',p)) for p in C.split(m.group(4))]; ps=[p[1] for p in ps if p]
    if '::' in m.group(3): ps.append('this')
    T=Target('0x'+v); d='/root/s/perm/w/g'+v; os.makedirs(d,exist_ok=True); mk=markers(f'queue/attempted/{v}/best.cpp')
    try: base=evalb(T,d,[s],mk)[0]
    except Exception as e: return v,repr(e)[:60]
    best=(base,None,None)
    for h in r:
        t,_,n,_,_,rd,_=h; k=rd-n
        if k<=0 or k>2: continue
        dm=re.search(r'^([ \t]*[^\n;(){}]*?[\s\*&])(\w+)\(([^;\n{}]*)\)([^;\n]*;[ \t]*//\s*0x0*%s\b)'%t,s,re.M|re.I)
        if not dm or '...' in dm[3]: continue
        name=dm[2]; L=[]; V=ps+['0','1']
        for combo in itertools.product(V,repeat=k):
            for ty in ('void*','int'):
                if ty=='int' and k==2: continue
                pd=dm[3].strip(); pd='' if pd=='void' else pd
                nd=dm[1]+name+'('+', '.join(([pd] if pd else [])+[f'{ty} aExtra{i}' for i in range(k)])+')'+dm[4]
                x=s
                for a,b,e in calls(s,name):
                    if a>=dm.start() and a<dm.end(): continue
                    inner=x[b:e].strip(); x=x[:b]+', '.join(([inner] if inner else [])+[f'({ty})({w})' if ty=='void*' else f'(int)(long long)({w})' for w in combo])+x[e:]
                x=x.replace(dm[0],nd,1); L.append((x,t,combo,ty))
        try: S=evalb(T,d,[q[0] for q in L[:60]],mk)
        except Exception: continue
        for sc,q in zip(S,L):
            if sc<best[0]: best=(sc,q[1:],q[0])
    return v,base,best
if __name__=='__main__':
    L=open(A[1]).read().splitlines(); o=open(A[2],'a')
    with mp.Pool(4) as p:
        for r in p.imap_unordered(job,L):
            o.write(json.dumps(r)+'\n'); o.flush()
            if len(r)==3 and r[2][1]: print(r[0],round(r[1],2),'->',round(r[2][0],2),r[2][1],flush=True)
