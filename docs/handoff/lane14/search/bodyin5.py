# bodyin.py OUT.jsonl NPROC [VA...]: puts verified callees' bodies into near-miss units as static noinline functions (the linker knew which registers they leave alone)
import sys,os,re,json,time,itertools
os.environ.pop('TMPDIR',None); os.chdir('/home/claude/iblis-2r'); sys.path[:0]=['/root/s/perm','/home/claude/s','tools']
Q='queue/'
DECL=re.compile(r'^(?!static|inline|template|using|typedef|#|//)([\w:<>*&\s]+?[\s*&])(sub_[0-9A-F]{16})\(([^;{]*)\)\s*(?:noexcept)?;[ \t]*//[ \t]*0x0*([0-9A-Fa-f]{9})[^\n]*\n(?://[ \t]*iblis: differs[^\n]*\n)?',re.M)
def src(va):
    for d in ('matched','submitted'):
        p=f'{Q}{d}/{va}/candidate.cpp'
        if os.path.exists(p): return open(p,errors='replace').read()
def brace(t,i):
    d=0; n=len(t)
    while i<n:
        c=t[i]
        if t.startswith('//',i): i=t.find('\n',i); continue
        if c=='"' :
            i+=1
            while t[i]!='"': i+=2 if t[i]=='\\' else 1
        elif c=="'" :
            i+=1
            while t[i]!="'": i+=2 if t[i]=='\\' else 1
        elif c=='{': d+=1
        elif c=='}':
            d-=1
            if d==0: return i+1
        i+=1
    return -1
def chunks(t):
    """top level pieces of a prelude"""
    out=[];i=0;s=0;d=0;n=len(t)
    while i<n:
        if d==0 and t.startswith('#',i) and (i==0 or t[i-1]=='\n'):
            j=i
            while True:
                j=t.find('\n',j); j=n if j<0 else j
                if t[j-1]=='\\': j+=1; continue
                break
            out.append(t[i:j+1]); i=s=j+1; continue
        if t.startswith('//',i): 
            i=t.find('\n',i); i=n if i<0 else i; 
            if d==0 and not t[s:i].split('//')[0].strip(): pass
            continue
        if t.startswith('/*',i): i=t.find('*/',i)+2; continue
        c=t[i]
        if c in '"\'':
            i+=1
            while t[i]!=c: i+=2 if t[i]=='\\' else 1
        elif c in '{(': d+=1
        elif c in ')}':
            d-=1
            if c=='}' and d==0:
                j=i+1
                m=re.match(r'\s*;',t[j:]); 
                k=t[s:i].lstrip()
                e=j+(m.end() if m else 0)
                if not m and re.match(r'(?:(?://[^\n]*\n|\s)*)(?:typedef|union|struct|class|enum)\b',k) and not re.search(r'\)\s*(?:const|noexcept|:[^{]*)?\s*\{',k): i+=1; continue
                q=t.find('\n',e); q=n if q<0 else q+1
                out.append(t[s:q]); i=s=q; continue
        elif c==';' and d==0:
            q=t.find('\n',i); q=n if q<0 else q+1
            # iblis comment lines stay with the declaration
            while t.startswith('// iblis: differs',q): q=t.find('\n',q)+1
            out.append(t[s:q]); i=s=q; continue
        i+=1
    return out
def name(c):
    k=re.sub(r'//[^\n]*','',c).strip()
    m=re.match(r'(?:typedef\s+)?(?:struct|class|union|enum(?:\s+class)?)\s+(?:alignas\([^)]*\)\s*|__declspec\([^)]*\)+\s*)?(\w+)\s*(?::[^{;]*)?([{;])',k)
    if m: return ('T' if m[2]=='{' else 'F',m[1])
    m=re.match(r'typedef\b.*?(\w+)\s*(?:\([^;]*\))?;$',k,re.S) or re.match(r'using\s+(\w+)',k)
    if m:
        p=re.search(r'\(\s*\*\s*(\w+)\s*\)',k); return ('Y',p[1] if p and k.startswith('typedef') else m[1])
    if k.startswith('template'): return ('X',k)
    m=re.search(r'([\w:]+|operator[^\(]+)\s*\(',k)
    if m and not k.startswith('extern const') : return ('N' if '{' in k else 'D',m[1])
    m=re.search(r'(\w+)\s*(?:\[[^\]]*\]\s*)*(?:=[^;]*)?;',k)
    return ('G',m[1]) if m else ('?',k)
def embed(t,m):
    """caller text with the callee's body in place of its declaration, or None"""
    f=m[4].upper().rjust(9,'0'); b=src(f)
    if not b or 'iblis: std' in b and 'iblis: std' not in t: return None
    k=re.search(r'^// 0x0*%s[^\n]*\n((?:[^\n{;]*\n)?[^\n{;]*?\bsub_[0-9A-F]{16}\s*\()'%f,b,re.M)
    if not k: return None
    e=brace(b,b.index('{',k.start(1))); 
    if e<0: return None
    fn=b[k.start(1):e]
    if re.match(r'\s*(static|inline|__declspec|template)',fn): fn=re.sub(r'^\s*(?:static\s+|inline\s+|__declspec\(noinline\)\s*)+','',fn)
    pre=b[:k.start()]
    have={name(c) for c in chunks(t)}; H={}
    for a,n in have: H.setdefault(n,set()).add(a)
    top=[];mid=[]
    for c in chunks(pre):
        s=c.strip()
        if not s: continue
        if s.startswith('#'):
            if s not in t: (top if s.startswith('#include') or s.startswith('#define') else mid).append(s+'\n')
            continue
        a,n=name(c)
        if n in H and (a!='T' or 'T' in H[n]) and not (a=='F'): 
            if a in('D','N') and H[n]&{'D','N'} or a in('T','Y','G'): continue
        mid.append(c if c.endswith('\n') else c+'\n')
    body=''.join(mid)+f'// 0x{int(f,16):016X}\nstatic __declspec(noinline) {fn.lstrip()}\n'
    x=t[:m.start()]+body+t[m.end():]
    # other declarations of the same function
    for o in list(DECL.finditer(x)):
        if o[2]==m[2]: x=x.replace(o[0],'')
    if top:
        i=0
        ls=x.split('\n'); 
        while i<len(ls) and (ls[i].startswith('//') or ls[i].startswith('#define')): i+=1
        x='\n'.join(ls[:i]+[y.rstrip('\n') for y in top]+ls[i:])
    return x
KW=re.compile(r'^\s*(?:extern "C"|#)')
def embed2(t,m):
    """as embed, with every name of the callee's that the caller also has renamed, and the call through a cast"""
    f=m[4].upper().rjust(9,'0'); b=src(f)
    if not b or 'iblis: std' in b and 'iblis: std' not in t: return None
    k=re.search(r'^// 0x0*%s[^\n]*\n((?:[^\n{;]*\n)?[^\n{;]*?\b(sub_[0-9A-F]{16})\s*\()'%f,b,re.M)
    if not k: return None
    e=brace(b,b.index('{',k.start(1)))
    if e<0: return None
    fn=re.sub(r'^\s*(?:static\s+|inline\s+|__declspec\(noinline\)\s*)+','',b[k.start(1):e]); pre=b[:k.start()]
    ids=set(re.findall(r'\b[A-Za-z_]\w*\b',re.sub(r'//[^\n]*','',t))); ren=set(); top=[]; mid=[]
    for c in chunks(pre):
        s=c.strip()
        if not s: continue
        if s.startswith('#'):
            if s not in t: (top if s.startswith('#include') or s.startswith('#define') else mid).append(s+'\n')
            continue
        q=re.sub(r'//[^\n]*','',c).strip()
        if 'operator new' in q and '(' in q and ('operator new' in t or '#include <new>' in t+pre or '<vector>' in t+pre or '<memory>' in t+pre): continue
        if q.startswith('extern "C"') and re.sub(r'\s+','',q) in re.sub(r'\s+','',t): continue
        a,n=name(c)
        if a in 'TFYND' or a=='G':
            if q.startswith('extern "C"') and n in ids: continue
            if n in ids and re.fullmatch(r'\w+',n) and not n.startswith('_'): ren.add(n)
        if a=='T':
            for en in re.findall(r'enum\s*(?:class\s+)?\w*\s*(?::\s*[\w ]+)?\{([^}]*)\}',q):
                for w in re.findall(r'\b([A-Za-z_]\w*)\s*(?:=[^,]*)?(?:,|$)',en): 
                    if w in ids: ren.add(w)
        mid.append(c if c.endswith('\n') else c+'\n')
    ren.discard(k[2])
    sub=lambda s: re.sub(r'\b(%s)\b'%'|'.join(map(re.escape,sorted(ren))),r'\1_K%s'%f[-5:],s) if ren else s
    body=sub(''.join(mid))+f'// 0x{int(f,16):016X}\nstatic __declspec(noinline) {sub(fn).lstrip()}\n'
    dn='subdecl_'+f; x=t; 
    od=[o for o in DECL.finditer(t) if o[2]==m[2]]; o0=od[0]
    nd=o0[1]+dn+'('+o0[3]+');\n'
    head=t[:o0.start()]; tail=t[o0.end():]
    for o in od[1:]: tail=tail.replace(o[0],'')
    use=lambda s: re.sub(r'(?<![\w])%s\s*\('%m[2],'((decltype(&%s))&%s)('%(dn,m[2]),s)
    x=use(head)+nd+body+use(tail)
    if top:
        i=0; ls=x.split('\n')
        while i<len(ls) and (ls[i].startswith('//') or ls[i].startswith('#define')): i+=1
        x='\n'.join(ls[:i]+[y.rstrip('\n') for y in top]+ls[i:])
    return x
MD=re.compile(r'^([ \t]+)((?!return|virtual)[\w:<>*& \t]*?)(~?\w+)\(([^;{}()]*)\)([^;{}()]*);[ \t]*//[ \t]*0x0*([0-9A-Fa-f]{9})[^\n]*\n(?:[ \t]*//[ \t]*iblis: differs[^\n]*\n)?',re.M)
def freebody(f,ids):
    """the plain function at f as a static one, its names kept apart: (text, name) or None"""
    b=src(f)
    if not b: return None
    k=re.search(r'^// 0x0*%s[^\n]*\n((?:[^\n{;]*\n)?[^\n{;]*?)(?<![:~\w])(\w+)\s*\('%f,b,re.M)
    if not k or '::' in b[k.end(1):k.end()+0]: return None
    e=brace(b,b.index('{',k.start(1)))
    if e<0: return None
    fn=re.sub(r'^\s*(?:static\s+|inline\s+|__declspec\(noinline\)\s*)+','',b[k.start(1):e]); pre=b[:k.start()]; ren={k[2]}; top=[]; mid=[]
    if re.search(r'\b\w+::~?\w+\s*\([^;{]*\{',fn): return None
    for c in chunks(pre):
        s=c.strip()
        if not s: continue
        if s.startswith('#'): (top if s.startswith('#include') or s.startswith('#define') else mid).append(s+'\n'); continue
        q=re.sub(r'//[^\n]*','',c).strip()
        if 'operator new' in q and 'operator new' in ids: continue
        a,n=name(c)
        if q.startswith('extern "C"') and n in ids: continue
        if a in 'TFYNDG' and n in ids and re.fullmatch(r'\w+',n) and not n.startswith('_'): ren.add(n)
        mid.append(c if c.endswith('\n') else c+'\n')
    sub=lambda s: re.sub(r'\b(%s)\b'%'|'.join(map(re.escape,sorted(ren))),r'\1_K%s'%f[-5:],s)
    return top,sub(''.join(mid))+f'// 0x{int(f,16):016X}\nstatic __declspec(noinline) {sub(fn).lstrip()}\n',k[2]+'_K'+f[-5:],'iblis: std' in b
def embed3(t,m):
    f=m[6].upper().rjust(9,'0'); ids=set(re.findall(r'\b[A-Za-z_]\w*\b',re.sub(r'//[^\n]*','',t)))
    if 'operator new' in t or '#include <new>' in t or '<vector>' in t: ids.add('operator new')
    g=freebody(f,ids)
    if not g or g[3] and 'iblis: std' not in t: return None
    top,body,nm,_=g; p=0; st=None
    for c in chunks(t):
        i=t.find(c,p); 
        if i<=m.start()<i+len(c): st=i; ch=c; break
        p=i+len(c)
    if st is None: return None
    cm=re.search(r'(?:struct|class|union)\s+(?:alignas\([^)]*\)\s*|__declspec\([^)]*\)+\s*)?(\w+)[^;{]*\{',ch)
    if not cm or ch.count('{')>0 and '{' in ch[cm.end():m.start()-st] and ch[cm.end():m.start()-st].count('{')!=ch[cm.end():m.start()-st].count('}'): return None
    C=cm[1]; ps=[x.strip() for x in m[4].split(',')] if m[4].strip() and m[4].strip()!='void' else []; ty=[];an=[]
    for i,x in enumerate(ps):
        y=re.match(r'(.*[\s*&])(\w+)$',x,re.S)
        if y and y[2] not in('int','char','long','short','float','double','bool','unsigned') and not re.fullmatch(r'(?:const\s+)?(?:struct\s+)?',y[1]): ty.append(y[1].strip()); an.append(y[2])
        else: ty.append(x); an.append(f'p{i}_')
    ret=m[2].strip(); ctor=not ret or m[3].startswith('~'); r=ret or 'void'
    r=re.sub(r'^(?:static|inline|__forceinline|explicit)\s+','',r) if ret not in('explicit',) else 'void'
    pd=', '.join(f'{a} {b}' for a,b in zip(ty,an)); ar=', '.join(['const_cast<%s*>(this)'%C]+[f'static_cast<{a}>({b})' if a.endswith('&&') else b for a,b in zip(ty,an)])
    call=f'((%s(*)(%s))&{nm})({ar})'%('void' if ctor else r,', '.join([C+'*']+ty))
    line=f"{m[1]}__forceinline {'' if ctor else r+' '}{m[3]}({pd}){m[5]} {{ {'' if ctor or r=='void' else 'return '}{call}; }}\n"
    x=t[:st]+body+t[st:m.start()]+line+t[m.end():]
    if top:
        i=0; ls=x.split('\n')
        while i<len(ls) and (ls[i].startswith('//') or ls[i].startswith('#define')): i+=1
        x='\n'.join(ls[:i]+[y.rstrip('\n') for y in top if y.strip() not in t]+ls[i:])
    return x
def one(va):
    import perm
    r=dict(va=va)
    try:
        p=os.environ.get('SRC','')+f'/{va}.cpp' if os.environ.get('SRC') else f'{Q}attempted/{va}/best.cpp'; t=open(p,errors='replace').read(); M=[m for m in MD.finditer(t) if src(m[6].upper().rjust(9,'0'))]
        if not M: r['b0']=None; r['why']='no callee'; return r
        T=perm.Target('0x'+va); d=f'/root/s/perm/w/bi{va}'; os.makedirs(d,exist_ok=True)
        V=[('base',t)]
        for m in M[:8]:
            x=embed3(t,m)
            if x: V.append((m[3]+' '+m[6][-9:],x))
        if len(V)>2:
            x=t;n=0
            for m in M[:8]:
                q=next((o for o in MD.finditer(x) if o[6]==m[6] and o[3]==m[3]),None); y=embed3(x,q) if q else None
                if y: x=y;n+=1
            if n>1: V.append(('all',x))
        ps=[]
        for i,(l,x) in enumerate(V):
            b=f'{d}/m{i}.cpp'; open(b,'w').write(x); ps.append(b)
        R_=perm.compile_units(ps); s=[]
        for b in ps:
            try: s.append(perm.score(T,b,R_[b],perm.markers(b)) if R_.get(b) else 9999)
            except Exception: s.append(9999)
        r['b0']=s[0]; o=sorted(zip(s[1:],[l for l,_ in V[1:]],[x for _,x in V[1:]])); r['n']=len(o); r['comp']=sum(a<9999 for a in s[1:])
        if o:
            r['best']=o[0][0]; r['lab']=o[0][1]
            if o[0][0]<s[0]: os.makedirs('/root/s/perm/bibest',exist_ok=True); open(f'/root/s/perm/bibest/{va}.cpp','w').write(o[0][2])
            for a,l,x in o:
                if a>.05: break
                st,pr=perm.final(va,x)
                if st in('EQUAL','INCONSISTENT'):
                    r['st']=st; r['lab']=l; r['pr']=pr[:2]; open(f'/root/s/perm/bibest/{va}.cpp','w').write(x); break
    except BaseException as e: r['err']=repr(e)[:200]
    return r
if __name__=='__main__':
    from multiprocessing import Pool
    out,pn=sys.argv[1:3]; L=sys.argv[3:]
    if not L: 
        S=set(os.listdir(Q+'matched'))|set(os.listdir(Q+'submitted')); L=[v for v in os.listdir(Q+'attempted') if v not in S and os.path.exists(f'{Q}attempted/{v}/best.cpp')]
        def ds(v):
            try: return min([h.get('distance') if h.get('distance') is not None else 9999 for h in json.load(open(f'{Q}attempted/{v}/history.json'))])
            except Exception: return 9999
        L.sort(key=ds)
    done={json.loads(l)['va'] for l in open(out)} if os.path.exists(out) else set()
    L=[v for v in L if v not in done]
    with open(out,'a') as o, Pool(int(pn),maxtasksperchild=20) as p:
        for r in p.imap_unordered(one,L): o.write(json.dumps(r)+'\n'); o.flush()
