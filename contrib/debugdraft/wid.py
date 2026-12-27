"""wid.py: a pointer the wrapper cuts to an int stays a pointer"""
import re
W=re.compile(r'^(static __forceinline [^\n(]*?\bCall_(\w+)\([^\n]*?\) \{ (?:return )?(?:\([^()\n]*\))?(\w+)\()(.*)(\); \})[ \t]*$',re.M)
import flat
def wids(t):
    """[(name, new text)]: one per cut parameter, last: all"""
    out=[]; T=t
    for m in list(W.finditer(t)):
        cas=flat.split(m[4])
        for i,c in enumerate(cas):
            z=re.fullmatch(r'\((int|unsigned int|unsigned|long)\)\((?:unsigned )?(?:long long|__int64)\)(a\d+)',c)
            if not z: continue
            def ed(x):
                k=x.find(m[0]); 
                if k<0: return x
                d=None
                for d in re.finditer(r'^([^\n()]*\b'+m[3]+r'\()([^()\n]*)(\);[^\n]*)$',x[:k],re.M): pass
                if not d: return x
                P=flat.split(d[2]); 
                if i>=len(P): return x
                P[i]='void*'; n=list(cas); n[i]='(void*)'+z[2]
                y=m[1]+', '.join(n)+m[5]
                pre='' if x[:d.start()].rstrip().split('\n')[-1].startswith('// iblis: differs') else ''
                return x[:d.start()]+d[1]+', '.join(P)+d[3]+x[d.end():k]+y+x[k+len(m[0]):]
            q=ed(t)
            if q!=t: out.append((m[3]+':%d'%i,q)); cas0=cas
            T2=ed(T)
            if T2!=T: T=T2
    if len(out)>1: out.append(('all',T))
    return out
if __name__=='__main__':
    import sys,json,os,run as RR,judge
    from multiprocessing import Pool
    from collections import Counter
    done=json.load(open('done.json')); X=[]
    for y in json.load(open('best.json')):
        if y['ratio']<.3 or y['r'] in done or y['osize']>2500: continue
        s=y.get('src') or ''
        if s[:1]=='/' and len(s)<200:
            try: s=open(s).read()
            except Exception: continue
        w=wids(s)
        if w: X.append((y['r'],s,w))
    print(len(X),flush=True); os.makedirs('/tmp/wid',exist_ok=True)
    def one(a):
        v,s,w=a; ps=[]
        for k,x in [('0',s)]+[(str(i+1),x) for i,(_,x) in enumerate(w)]:
            p=f'/tmp/wid/{v}_{k}.cpp'; open(p,'w').write(x); ps.append(p)
        o=RR.compile_all(ps); r=[]
        for p in ps:
            try: r.append(round(judge.loose(o[p],p,v)['ratio'],4))
            except Exception: r.append(0)
        return v,r[0],[(n,q) for (n,_),q in zip(w,r[1:])]
    C=Counter()
    with Pool(3,RR.init) as p:
        for v,a,l in p.imap_unordered(one,X):
            print(v,a,l,flush=True)
            for n,q in l: C[n.split(':')[0]+(':+' if q>a else ':-' if q<a else ':=')]+=1
    print(sorted(C.items()))
