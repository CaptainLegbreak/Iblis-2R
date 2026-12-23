# sweep3.py OUT PROCS LISTFILE [MAXSCORE] : deterministic edits scored with jump targets:
#  copy: a fresh local copy of a variable from some statement on;  cond: `if (c) v = e;` -> fresh local `c ? e : v`
#  dup: move the statement after an if into its body / out of it;  split/join: a && b <-> nested ifs;  guard: if(c){..} return r -> if(!c) return r
import sys,os,re,json,time
sys.path.insert(0,'/root/s/perm')
from mut import Src,walk,apply,neg,STM
from wrapone import decl_name
def vars_of(s,f):
    """(name,type text,scope node,start) for params and single-declarator locals"""
    body=f.child_by_field_name('body'); out=[]
    dc=f.child_by_field_name('declarator')
    while dc is not None and dc.type!='function_declarator':
        dc=next((c for c in dc.children if c.type.endswith('declarator')),None)
    if dc is not None and dc.child_by_field_name('parameters'):
        for p in dc.child_by_field_name('parameters').children:
            if p.type!='parameter_declaration': continue
            ty=p.child_by_field_name('type'); d=p.child_by_field_name('declarator')
            if not ty or not d: continue
            i,st=decl_name(d)
            if i: out.append((i.text.decode(),q(p,ty,st),body,body.start_byte))
    for n in walk(body):
        if n.type!='declaration': continue
        ds=[c for c in n.children if c.type in('init_declarator','identifier','pointer_declarator')]
        if len(ds)!=1 or any(c.type=='storage_class_specifier' for c in n.children): continue
        ty=n.child_by_field_name('type'); d=ds[0]
        if not ty: continue
        if d.type=='init_declarator':
            v=d.child_by_field_name('value')
            if v is None or v.type in('argument_list','initializer_list'): continue
            d=d.child_by_field_name('declarator')
        i,st=decl_name(d)
        if i: out.append((i.text.decode(),q(n,ty,st),n.parent,n.end_byte))
    return out
def q(n,ty,st):
    c='const ' if any(c.type=='type_qualifier' and c.text==b'const' for c in n.children) and st else ''
    return c+ty.text.decode()+re.sub(r'\* const$','*',st)
def ids(n,name): return [x for x in walk(n) if x.type=='identifier' and x.text.decode()==name]
def modified(x):
    p=x.parent
    while p is not None and p.type=='parenthesized_expression': x,p=p,p.parent
    if p is None: return False
    if p.type=='update_expression': return True
    if p.type=='assignment_expression' and p.child_by_field_name('left')==x: return True
    if p.type=='pointer_expression' and p.children[0].text==b'&': return True
    if p.type=='lambda_capture_specifier' : return True
    return False
def comp(n): return [c for c in n.children if c.type in STM or c.type in('switch_statement','labeled_statement','goto_statement','break_statement','continue_statement')]
def gen(text):
    s=Src(text); R=[]
    def add(l,e): R.append((l,apply(s,e)))
    for f in s.fns:
        body=f.child_by_field_name('body'); V=vars_of(s,f)
        CS=[n for n in walk(body) if n.type=='compound_statement']
        for name,ty,scope,start in V:
            if ty in('auto','void'): continue
            for C in CS:
                if not(C.start_byte>=scope.start_byte and C.end_byte<=scope.end_byte): continue
                st=[x for x in comp(C) if x.start_byte>=start]
                for k,x in enumerate(st):
                    if not ids(x,name) : continue
                    u=[y for z in st[k:] for y in ids(z,name)]
                    mod=any(modified(y) for y in u)
                    if mod:
                        if C!=scope: continue
                        lp=C.parent; bad=False
                        while lp is not None and lp!=f:
                            if lp.type in('for_statement','while_statement','do_statement'): bad=True
                            lp=lp.parent
                        if bad: continue
                    if len(u)<1: continue
                    nn=name+'_2'; ren=[(y.start_byte,y.end_byte,nn) for y in u]
                    add('copy %s@%d'%(name,s.text[:0].count('')+text.encode()[:x.start_byte].count(b'\n')+1),[(x.start_byte,x.start_byte,'%s %s = %s;\n'%(ty,nn,name))]+ren)
                    if not mod: add('cref %s@%d'%(name,text.encode()[:x.start_byte].count(b'\n')+1),[(x.start_byte,x.start_byte,'%s const& %s = %s;\n'%(ty,nn,name))]+ren)
                    if x.type=='if_statement' and mod and x.child_by_field_name('alternative') is None:
                        b=x.child_by_field_name('consequence'); b=comp(b)[0] if b.type=='compound_statement' and len(comp(b))==1 else b
                        if b.type=='expression_statement' and b.children[0].type=='assignment_expression':
                            a=b.children[0]; c=s.tx(x.child_by_field_name('condition'))
                            if s.tx(a.child_by_field_name('left'))==name and s.tx(a.child_by_field_name('operator'))=='=':
                                r2=[(y.start_byte,y.end_byte,nn) for z in st[k+1:] for y in ids(z,name)]
                                add('cond %s@%d'%(name,text.encode()[:x.start_byte].count(b'\n')+1),[(x.start_byte,x.end_byte,'%s %s = %s ? %s : %s;'%(ty,nn,c,s.tx(a.child_by_field_name('right')),name))]+r2)
        for C in CS:
            st=comp(C)
            for k,x in enumerate(st):
                if x.type!='if_statement': continue
                ln=text.encode()[:x.start_byte].count(b'\n')+1
                con=x.child_by_field_name('consequence'); alt=x.child_by_field_name('alternative'); c=x.child_by_field_name('condition')
                ct=s.tx(c)
                if alt is None and k+1<len(st) and st[k+1].type in('expression_statement','if_statement','return_statement'):
                    y=st[k+1]; b=s.tx(con); b=b[1:-1] if con.type=='compound_statement' else b
                    add('dupin@%d'%ln,[(con.start_byte,con.end_byte,'{ '+b+' '+s.tx(y)+' }'),(y.start_byte,y.end_byte,'')])
                    if y.type=='return_statement' and not re.search(r'\breturn\b[^;]*;\s*\}?$',s.tx(con)):
                        add('retin@%d'%ln,[(con.start_byte,con.end_byte,'{ '+b+' '+s.tx(y)+' }')])
                    if y.type=='return_statement' and len(st)==k+2:
                        try: ng=neg(ct[1:-1])
                        except Exception: ng=None
                        g=ng or '!'+ct
                        add('guard@%d'%ln,[(x.start_byte,y.end_byte,'if (%s) %s\n%s\n%s'%(g,s.tx(y),b,s.tx(y)))])
                if con.type=='compound_statement' and alt is None:
                    cc=comp(con)
                    if len(cc)>1 and cc[-1].type=='expression_statement': add('dupout@%d'%ln,[(cc[-1].start_byte,cc[-1].end_byte,''),(x.end_byte,x.end_byte,'\n'+s.tx(cc[-1]))])
                    if len(cc)==1 and cc[0].type=='if_statement' and cc[0].child_by_field_name('alternative') is None:
                        c2=s.tx(cc[0].child_by_field_name('condition')); add('join@%d'%ln,[(x.start_byte,x.end_byte,'if (%s && %s) %s'%(ct,c2,s.tx(cc[0].child_by_field_name('consequence'))))])
                e=next((z for z in c.children if z.type=='binary_expression'),None)
                L=[]
                while e is not None and e.type=='binary_expression' and s.tx(e.child_by_field_name('operator'))=='&&':
                    L.append(e); e=e.child_by_field_name('left')
                if alt is None:
                    for e in L:
                        o=e.child_by_field_name('operator'); full=c.start_byte+1
                        add('split@%d'%ln,[(x.start_byte,x.end_byte,'if (%s) { if (%s) %s }'%(s.b[full:o.start_byte].decode(),s.b[o.end_byte:c.end_byte-1].decode(),s.tx(con)))])
    seen=set(); out=[]
    for l,t in R:
        if t not in seen: seen.add(t); out.append((l,t))
    return out
import importlib.machinery,importlib.util
_l=importlib.machinery.SourceFileLoader('bz','/usr/local/bin/bz'); _sp=importlib.util.spec_from_loader('bz',_l); bz=importlib.util.module_from_spec(_sp); _l.exec_module(bz)
def new(text):
    out=[(l,t) for l,t in gen(text) if l.startswith('cref')]
    s=Src(text)
    try:
        s2,N=bz.az.sites(text)
        for i,n in enumerate(N): out.append(('A%d %s'%(i,s2.tx(n)[:24]),bz.az.build(s2,[n])))
    except Exception: pass
    for f in s.fns:
        for C in walk(f.child_by_field_name('body')):
            if C.type!='compound_statement': continue
            st=comp(C)
            for x,y in zip(st,st[1:]):
                # T v = e; v op= g;  ->  T v = e op g;
                if y.type=='expression_statement' and y.children[0].type=='assignment_expression':
                    a=y.children[0]; op=s.tx(a.child_by_field_name('operator')); l=s.tx(a.child_by_field_name('left')); r=s.tx(a.child_by_field_name('right'))
                    if len(op)<2 or op in('==',): continue
                    if x.type=='declaration':
                        d=x.child_by_field_name('declarator')
                        if d is not None and d.type=='init_declarator' and s.tx(d.child_by_field_name('declarator'))==l:
                            v=d.child_by_field_name('value'); out.append(('fold@%d'%(text.encode()[:x.start_byte].count(b'\n')+1),apply(s,[(v.start_byte,v.end_byte,'(%s) %s (%s)'%(s.tx(v),op[:-1],r)),(y.start_byte,y.end_byte,'')])))
                    elif x.type=='expression_statement' and x.children[0].type=='assignment_expression' and s.tx(x.children[0].child_by_field_name('left'))==l and s.tx(x.children[0].child_by_field_name('operator'))=='=':
                        v=x.children[0].child_by_field_name('right'); out.append(('fold@%d'%(text.encode()[:x.start_byte].count(b'\n')+1),apply(s,[(v.start_byte,v.end_byte,'(%s) %s (%s)'%(s.tx(v),op[:-1],r)),(y.start_byte,y.end_byte,'')])))
    return out
def one(a):
    va,mx=a
    import perm; R=perm.R
    if any(os.path.isdir(f'{R}/queue/{q}/{va}') for q in('matched','submitted')): return dict(va=va,skip=1)
    p=f'{R}/queue/attempted/{va}/best.cpp'
    if not os.path.exists(p): return dict(va=va,skip=2)
    try:
        src=open(p,errors='replace').read(); t0=time.time(); T=perm.Target('0x'+va); d=f'/root/s/perm/w/s4{va}'; os.makedirs(d,exist_ok=True)
        b=f'{d}/base.cpp'; open(b,'w').write(src); dr=perm.markers(b); b0=perm.evalb(T,d,[src],dr)[0]
        if b0>=mx: return dict(va=va,b0=b0)
        X=new(src)[:160]
        if not X: return dict(va=va,b0=b0,n=0)
        sc=[]; 
        for i in range(0,len(X),32): sc+=perm.evalb(T,d,[x[1] for x in X[i:i+32]],dr)
        o=sorted(range(len(X)),key=lambda i:sc[i]); n1=len(X)
        if sc[o[0]]>0.05 and sc[o[0]]<b0:   # second step from the best two
            for i in [i for i in o[:2] if sc[i]<b0]:
                try: Y=[(X[i][0]+' + '+l,t) for l,t in bz.gens(X[i][1])][:160]
                except Exception: Y=[]
                for j in range(0,len(Y),32): sc+=perm.evalb(T,d,[x[1] for x in Y[j:j+32]],dr)
                X+=Y
            o=sorted(range(len(X)),key=lambda i:sc[i])
        k=o[0]; r=dict(va=va,b0=b0,best=sc[k],lab=X[k][0],n=len(X),t=round(time.time()-t0))
        if sc[k]<b0: os.makedirs('/root/s/perm/s4best',exist_ok=True); open(f'/root/s/perm/s4best/{va}.cpp','w').write(X[k][1])
        if sc[k]<=0.05:
            for k in o[:6]:
                if sc[k]<=0.05:
                    st,pr=perm.final(va,X[k][1]); r['st']=st; r['pr']=[str(q)[:160] for q in pr[:2]]; r['lab']=X[k][0]
                    if st in('EQUAL','INCONSISTENT'): open(f'/root/s/perm/s4best/{va}.cpp','w').write(X[k][1]); break
        return r
    except Exception as e: return dict(va=va,err=repr(e)[:160])
if __name__=='__main__':
    from multiprocessing import Pool
    out,pn,lf=sys.argv[1:4]; mx=float(sys.argv[4]) if len(sys.argv)>4 else 25
    done={json.loads(l)['va'] for l in open(out)} if os.path.exists(out) else set()
    L=[(v,mx) for v in open(lf).read().split() if v not in done]
    with open(out,'a') as o, Pool(int(pn),maxtasksperchild=40) as p:
        for r in p.imap_unordered(one,L): o.write(json.dumps(r)+'\n'); o.flush()
