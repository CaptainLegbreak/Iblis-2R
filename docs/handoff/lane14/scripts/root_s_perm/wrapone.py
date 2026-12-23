# wrapone.py: every way to put one local (or one by-value parameter of a function) in a one-member struct.
# sites(text,va) -> list of (label, edits); sweep: wrapone.py OUT PROCS LISTFILE [MAXSCORE]
import sys,os,re,json,time
sys.path.insert(0,'/root/s/perm')
from mut import Src,walk,apply
WD='template <class T> struct OneMember { T v; };\n'
def decl_name(d):
    # declarator -> (identifier node, stars text) for plain or pointer declarators
    st=''
    while d.type=='pointer_declarator':
        q=[c.text.decode() for c in d.children if c.type=='type_qualifier' and False]
        st+='*'+(' const' if any(c.type=='type_qualifier' and c.text==b'const' for c in d.children) else ''); d=[c for c in d.children if c.type in('pointer_declarator','identifier')]
        if not d: return None,None
        d=d[0]
    return (d,st) if d.type=='identifier' else (None,None)
SC={'float','double','bool','void','auto'}
def uses(s,scope,start,name):
    out=[]
    for n in walk(scope):
        if n.type=='identifier' and n.start_byte>=start and n.text.decode()==name:
            p=n.parent
            if p.type in('qualified_identifier',): return None
            out.append(n)
        if n.type in('lambda_expression',) and False: return None
    return out
def sites(text,only=None):
    s=Src(text); R=[]
    for f in s.fns:
        body=f.child_by_field_name('body')
        for n in walk(body):
            if n.type!='declaration': continue
            ds=[c for c in n.children if c.type in('init_declarator','identifier','pointer_declarator')]
            if len(ds)!=1 or any(c.type=='storage_class_specifier' for c in n.children): continue
            ty=n.child_by_field_name('type')
            if not ty or ty.text.decode() in SC: continue
            d=ds[0]; val=None
            if d.type=='init_declarator':
                val=d.child_by_field_name('value'); dd=d.child_by_field_name('declarator')
                if val is None or val.type in('initializer_list','argument_list'): continue
            else: dd=d
            idn,st=decl_name(dd)
            if not idn: continue
            nm=idn.text.decode(); quals=[c.text.decode() for c in n.children if c.type=='type_qualifier']
            base=' '.join(quals+[ty.text.decode()])+st
            if '*' not in st and quals==['const']: base=ty.text.decode()
            base=re.sub(r'\* const$','*',base)
            scope=n.parent; us=uses(s,scope,n.end_byte,nm)
            if not us: continue
            # shadowing: another declaration of the name inside
            if sum(1 for u in us if u.parent.type in('init_declarator','pointer_declarator','declaration','parameter_declaration') and (u.parent.child_by_field_name('declarator')==u)): continue
            ed=[(n.start_byte,n.end_byte,'OneMember<%s> %s%s;'%(base,nm,(' = { '+s.tx(val)+' }') if val else ''))]
            ed+=[(u.start_byte,u.end_byte,nm+'.v') for u in us]
            R.append((nm,ed))
        dc=f.child_by_field_name('declarator')
        while dc is not None and dc.type in('pointer_declarator','reference_declarator'):
            dc=next((c for c in dc.children if c.type in('function_declarator','pointer_declarator','reference_declarator')),None)
        if dc is None or dc.type!='function_declarator': continue
        head=s.b[f.start_byte:body.start_byte].decode()
        if 'inline' in head or 'static' in head or 'template' in head: continue
        pl=dc.child_by_field_name('parameters')
        fn=dc.child_by_field_name('declarator').text.decode().split('::')[-1]
        if s.text.count(fn)!=1 and '::' not in dc.child_by_field_name('declarator').text.decode(): 
            if len(re.findall(r'\b%s\s*\('%re.escape(fn),s.text))!=1: continue
        elif '::' in dc.child_by_field_name('declarator').text.decode(): continue
        for p in pl.children:
            if p.type!='parameter_declaration': continue
            ty=p.child_by_field_name('type'); d=p.child_by_field_name('declarator')
            if not ty or not d or ty.text.decode() in SC and '*' not in s.tx(p): continue
            idn,st=decl_name(d)
            if not idn: continue
            nm=idn.text.decode(); quals=[c.text.decode() for c in p.children if c.type=='type_qualifier']
            base=re.sub(r'\* const$','*',' '.join(quals+[ty.text.decode()])+st)
            us=uses(s,body,body.start_byte,nm)
            if not us: continue
            ed=[(p.start_byte,p.end_byte,'OneMember<%s> %s'%(base,nm))]+[(u.start_byte,u.end_byte,nm+'.v') for u in us]
            R.append(('('+nm+')',ed))
    return s,R
def build(s,eds):
    e=[x for ed in eds for x in ed]; ee=sorted(e)
    # nested edits (a use inside another wrapped initialiser): refuse
    if any(a[1]>b[0] for a,b in zip(ee,ee[1:])):
        # apply the outer initialiser with inner uses replaced
        out=[]; ee.sort(key=lambda x:(x[0],-x[1])); i=0
        while i<len(ee):
            a=ee[i]; inner=[b for b in ee[i+1:] if b[0]>=a[0] and b[1]<=a[1]]
            if inner:
                raw=s.b[a[0]:a[1]].decode(); r=a[2]
                for b in inner:
                    nm=s.b[b[0]:b[1]].decode()
                    r=re.sub(r'(?<![\w.>])%s\b(?!\.v)(?=[^=]*\})'%re.escape(nm),b[2],r) if '= {' in r else r
                out.append((a[0],a[1],r)); i+=1+len(inner)
            else: out.append(a); i+=1
        e=out; ee=sorted(e)
        if any(a[1]>b[0] for a,b in zip(ee,ee[1:])): return None
    t=apply(s,e)
    m=re.search(r'^(?!#|//|\s*$)',t,re.M); i=m.start() if m else 0
    # after the includes
    inc=[x.end() for x in re.finditer(r'^#[^\n]*\n',t,re.M)]; i=max(inc) if inc else i
    return t[:i]+WD+t[i:]
def one(a):
    va,mx=a
    import perm
    R=perm.R
    if any(os.path.isdir(f'{R}/queue/{q}/{va}') for q in('matched','submitted')): return dict(va=va,skip=1)
    p=f'{R}/queue/attempted/{va}/best.cpp'
    if not os.path.exists(p): return dict(va=va,skip=2)
    try:
        src=open(p,errors='replace').read(); t0=time.time()
        T=perm.Target('0x'+va); d=f'/root/s/perm/w/one{va}'; os.makedirs(d,exist_ok=True); b=f'{d}/base.cpp'; open(b,'w').write(src); dr=perm.markers(b)
        b0=perm.evalb(T,d,[src],dr)[0]
        if b0>=mx: return dict(va=va,b0=b0,t=round(time.time()-t0))
        s,S=sites(src); S=S[:40]
        X=[];L=[]
        for n,e in S:
            t=build(s,[e])
            if t: X.append(t);L.append([n])
        if not X: return dict(va=va,b0=b0,n=0)
        sc=[]
        for i in range(0,len(X),32): sc+=perm.evalb(T,d,X[i:i+32],dr)
        # second round: pairs with the best three
        o=sorted(range(len(X)),key=lambda i:sc[i])
        if min(sc)>0:
            Y=[];M=[]; E={tuple(L[i]):S for i in range(len(L))}
            by={n:e for n,e in S}
            for i in [k for k in o[:3] if sc[k]<b0]:
                for n,e in S:
                    if n==L[i][0]: continue
                    t=build(s,[by[L[i][0]],e])
                    if t: Y.append(t);M.append(L[i]+[n])
            for i in range(0,len(Y),32): sc+=perm.evalb(T,d,Y[i:i+32],dr)
            X+=Y;L+=M; o=sorted(range(len(X)),key=lambda i:sc[i])
        k=o[0]; r=dict(va=va,b0=b0,best=sc[k],lab=L[k],n=len(X),t=round(time.time()-t0))
        if sc[k]<b0: os.makedirs('/root/s/perm/onebest',exist_ok=True); open(f'/root/s/perm/onebest/{va}.cpp','w').write(X[k])
        if sc[k]<=0.05:
            for k in o[:6]:
                if sc[k]<=0.05:
                    st,pr=perm.final(va,X[k]); r['st']=st; r['pr']=[str(q)[:160] for q in pr[:2]]
                    if st in('EQUAL','INCONSISTENT'): open(f'/root/s/perm/onebest/{va}.cpp','w').write(X[k]); break
        return r
    except Exception as e: return dict(va=va,err=repr(e)[:160])
if __name__=='__main__':
    import multiprocessing as mp
    out,pr,lf=sys.argv[1:4]; mx=float(sys.argv[4]) if len(sys.argv)>4 else 25
    V=open(lf).read().split(); done={json.loads(l)['va'] for l in open(out)} if os.path.exists(out) else set()
    with mp.Pool(int(pr),maxtasksperchild=25) as p, open(out,'a') as f:
        for r in p.imap_unordered(one,[(v,mx) for v in V if v not in done]): f.write(json.dumps(r)+'\n'); f.flush()
