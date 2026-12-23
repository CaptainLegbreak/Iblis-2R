# sweep5.py OUT PROCS LISTFILE : beam search (3 deep) from the best source of the earlier sweeps, with const references among the edits
import sys,os,re,json,time
sys.path.insert(0,'/root/s/perm')
import sweep4,sweep3
bz=sweep4.bz
def gens(t):
    try: c=[x for x in sweep4.gen(t) if x[0].startswith('cref')]
    except Exception: c=[]
    seen=set(); o=[]
    for l,x in c+bz.gens(t):
        if x not in seen: seen.add(x); o.append((l,x))
    return o
def novol(t):
    x=re.sub(r'\*static_cast<([^;<>]*?) ?volatile ?\*>\(&([^()]*)\)',r'(\2)',t)
    x=re.sub(r'\*\((?:const )?volatile [^()]*\*\)&([\w.>\-]+)',r'(\1)',x)
    return x
def one(va):
    os.environ.pop('TMPDIR',None); os.chdir('/home/claude/iblis-2r'); LIM=float(os.environ.get('LIM','70')); t0=time.time()
    try:
        import perm
        q=f'queue/attempted/{va}/best.cpp'
        if not os.path.exists(q): return {'va':va,'gone':1}
        T=perm.Target('0x'+va); d=f'/root/s/perm/w/s5{va}'; os.makedirs(d,exist_ok=True)
        S=[('b',open(q,errors='replace').read())]
        for k in '34':
            p=f'/root/s/perm/s{k}best/{va}.cpp'
            if os.path.exists(p): S.append((k,open(p).read()))
        for l,t in list(S):
            n=novol(t)
            if n!=t: S.append((l+'nv',n))
        b=d+'/base.cpp'; open(b,'w').write(S[0][1]); dr=perm.markers(b)
        B=sorted(zip(perm.evalb(T,d,[t for l,t in S],dr),[l for l,t in S],[t for l,t in S])); b0=B[0][0]; seen={t for l,t in S}; n=0; st='';pr=[]
        def hit(R):
            for s,l,x in R:
                if s>.05: return None
                st,pr=perm.final(va,x)
                if st in('EQUAL','INCONSISTENT'): return (s,l,x,st,pr)
        h=hit(B)
        for D in range(3):
            if h: break
            X=[]
            for s,l,t in B[:5]:
                k=0
                for m,x in gens(t):
                    if x in seen: continue
                    seen.add(x); X.append((l+' > '+m,x)); k+=1
                    if k>=(170 if D==0 else 110): break
            R=[]
            for i in range(0,len(X),32):
                if time.time()-t0>LIM: break
                R+=[(s,l,x) for s,(l,x) in zip(perm.evalb(T,d,[y[1] for y in X[i:i+32]],dr),X[i:i+32])]
            n+=len(R); R.sort(key=lambda r:(r[0],r[1])); h=hit(R)
            if h or not R: break
            B=sorted(R+B,key=lambda r:(r[0],r[1]))[:5]
            if time.time()-t0>LIM: break
        o=h or B[0]
        os.makedirs('/root/s/perm/s5best',exist_ok=True); open(f'/root/s/perm/s5best/{va}.cpp','w').write(o[2])
        return {'va':va,'b0':b0,'best':o[0],'lab':o[1],'n':n,'t':int(time.time()-t0),'st':h[3] if h else '','pr':h[4] if h else []}
    except Exception as e: return {'va':va,'err':repr(e)[:200]}
if __name__=='__main__':
    from multiprocessing import Pool
    out,pn,lf=sys.argv[1:4]
    done={json.loads(l)['va'] for l in open(out)} if os.path.exists(out) else set()
    L=[v for v in open(lf).read().split() if v not in done]
    with open(out,'a') as o, Pool(int(pn),maxtasksperchild=20) as p:
        for r in p.imap_unordered(one,L): o.write(json.dumps(r)+'\n'); o.flush()
