"""memsweep.py OUT PROCS LIST : tries memset(&X, 0, sizeof(X)) for every zero store of the best source, one at a time and in pairs, then keeps the best and goes on"""
import sys,os,json,re,time,shutil; sys.path.insert(0,'/root/s/perm')
import multiprocessing as mp
PR='extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);\n#pragma intrinsic(memset)\n'
Z=re.compile(r'(?:0|0x0|0u|0ull|0ll|nullptr|NULL|false|0\.0f|0\.f|\(?\([\w ]+\*?\)\s*0\)?)$')
def cands(t):
    import mut
    s=mut.Src(t); out=[]
    for n in s.nodes:
        if n.type=='expression_statement' and n.children and n.children[0].type=='assignment_expression':
            a=n.children[0]; l,o,r=(a.child_by_field_name(k) for k in('left','operator','right'))
            if s.tx(o)!='=': continue
            ls=[l]
            while r.type=='assignment_expression': ls.append(r.child_by_field_name('left')); r=r.child_by_field_name('right')
            if not Z.match(s.tx(r)) : continue
            if any(x.type not in('field_expression','subscript_expression','identifier','pointer_expression') for x in ls): continue
            if len(ls)==1 and l.type=='identifier' and re.search(r'[\*&\w]\s+%s\b'%re.escape(s.tx(l)),t.split('{')[-1]): pass
            out.append([(n.start_byte,n.end_byte,' '.join('memset(&%s, 0, sizeof(%s));'%(s.tx(x),s.tx(x)) for x in ls))])
    for f in s.fns:
        il=[c for c in f.children if c.type=='field_initializer_list']; b=f.child_by_field_name('body')
        if not il: continue
        it=[c for c in il[0].children if c.type=='field_initializer']
        for k,x in enumerate(it):
            m=re.fullmatch(r'(\w+)\((.*)\)',s.tx(x),re.S)
            if not m or (m[2].strip() and not Z.match(m[2].strip())): continue
            if len(it)==1: e=(il[0].start_byte,x.end_byte,'')
            elif k==0: e=(x.start_byte,it[1].start_byte,'')
            else: e=(it[k-1].end_byte,x.end_byte,'')
            out.append([e,(b.start_byte+1,b.start_byte+1,' memset(&%s, 0, sizeof(%s)); '%(m[1],m[1]))])
    r=[]
    for e in out:
        q=mut.apply(s,e)
        if '#pragma intrinsic(memset)' not in q:
            m=re.match(r'(?:\s*//[^\n]*\n)*',q)
            q=re.sub(r'extern "C" void\* (?:__cdecl )?memset\([^;]*;\n','',q)
            q=q[:m.end()]+PR+q[m.end():]
        r.append(q)
    return r[:40]
def work(v):
    if os.path.exists('/root/s/perm/STOP'): return None
    import perm; from perm import evalb,R,Target,markers,final
    if any(os.path.isdir(f'{R}/queue/{q}/{v}') for q in('matched','submitted')): return dict(va=v,skip=1)
    p=f'{R}/queue/attempted/{v}/best.cpp'
    if not os.path.exists(p): return dict(va=v,skip=2)
    t=open(p,errors='replace').read().replace('\r',''); d=f'/root/s/perm/w/m{v}'; os.makedirs(d,exist_ok=True)
    try:
        T=Target('0x'+v); open(d+'/b.cpp','w').write(t); dr=markers(d+'/b.cpp'); cur=b0=None; s=t; n=0
        for rnd in range(4):
            C=cands(s)
            if not C: break
            sc=evalb(T,d,([s] if cur is None else [])+C,dr)
            if cur is None: cur=b0=sc.pop(0)
            n+=len(C); k=min(range(len(C)),key=lambda i:sc[i])
            if sc[k]>=cur: break
            cur,s=sc[k],C[k]
        r=dict(va=v,b0=b0,best=cur,n=n)
        if cur is not None and cur<b0:
            os.makedirs(f'{R}/work/{v}',exist_ok=True); open(f'{R}/work/{v}/mem.cpp','w').write(s)
            if cur<=0.05: r['res']=' '.join([final(v,s)[0]]+final(v,s)[1][:1])[:200]
        return r
    except (Exception,SystemExit) as e: return dict(va=v,err=repr(e)[:150])
    finally: shutil.rmtree(d,ignore_errors=True)
if __name__=='__main__':
    out,pr,lf=sys.argv[1:4]; L=open(lf).read().split(); done={json.loads(l)['va'] for l in open(out)} if os.path.exists(out) else set()
    L=[v for v in dict.fromkeys(L) if v not in done and v!='-']
    with mp.Pool(int(pr),maxtasksperchild=30) as p, open(out,'a') as f:
        for r in p.imap_unordered(work,L):
            if r: f.write(json.dumps(r)+'\n'); f.flush()
