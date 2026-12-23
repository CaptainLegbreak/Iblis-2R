# slice.py : self-contained candidate for one FreeType function. gen(va, name, mod) -> text
import sys,re,os,glob,pickle,functools; sys.path.insert(0,'/root'); from bt import *
from common import Obj
V=os.environ.get('FTV','2.9.1'); R='/root/ftdl/src/freetype-'+V; PP='/root/ftdl/pp/'+V; OD='/root/x/ft/'+V
ID=re.compile(r'\b[A-Za-z_]\w*\b')
def strip(s): return re.sub(r'/\*.*?\*/|//[^\n]*|"(\\.|[^"\\])*"|\'(\\.|[^\'\\])*\'',' ',s,flags=re.S)
SRC={p:open(p,errors='replace').read() for p in glob.glob(R+'/src/**/*.[ch]',recursive=True)+glob.glob(R+'/include/**/*.h',recursive=True)}
def items(t):
    out=[]; i=0; n=len(t); st=0; d=0; par=0
    while i<n:
        c=t[i]
        if c in '"\'':
            j=i+1
            while t[j]!=c: j+=2 if t[j]=='\\' else 1
            i=j+1; continue
        if c=='(': par+=1
        elif c==')': par-=1
        elif c=='{':
            h=t[st:i].strip()
            if d==0 and re.fullmatch(r'extern\s*"C"(\s*\+\+)?',h): st=i+1; i+=1; continue
            d+=1
        elif c=='}':
            if d==0: st=i+1; i+=1; continue
            d-=1
            if d==0 and par==0:
                h=t[st:i]; k=h.index('{')
                if h[:k].rstrip().endswith(')'): out.append(t[st:i+1].strip()); st=i+1
        elif c==';' and d==0 and par==0:
            x=t[st:i+1].strip(); st=i+1
            if x!=';': out.append(x)
        i+=1
    return out
@functools.lru_cache(None)
def tu(mod):
    I=items(re.sub(r'^[ \t]*#[^\n]*$','',open('%s/%s.cpp'%(PP,mod)).read(),flags=re.M)); D={}; 
    for n,x in enumerate(I):
        k=x.split('{')[0] if '{' in x else x
        if x.endswith('}') and '{' in x and k.rstrip().endswith(')'):
            nm=re.search(r'(\w+)\s*\($',k[:k.index('(')+1] if '(' in k else k)
            D.setdefault(nm.group(1),{})['def']=n; continue
        if x.startswith('typedef'):
            b=x
            m=re.match(r'typedef\s+(struct|union|enum)\s+(\w+)?\s*\{',x)
            if m:
                body=x[x.index('{'):x.rindex('}')+1]; tail=x[x.rindex('}')+1:]
                for q in ID.findall(tail): D.setdefault(q,{})['type']=n
                if m.group(2): D.setdefault(m.group(2),{})['type']=n
                if m.group(1)=='enum':
                    for q in re.findall(r'[{,]\s*(\w+)',strip(body)): D.setdefault(q,{})['enumr']=n
                continue
            m=re.search(r'\(\s*\*\s*(\w+)\s*\)\s*\(',x)
            if m: D.setdefault(m.group(1),{})['type']=n; continue
            m=re.search(r'(\w+)\s*(\[[^\]]*\]\s*)*;$',x) or re.search(r'(\w+)\s*\)?\s*\(',x)
            D.setdefault(m.group(1),{})['type']=n; continue
        m=re.match(r'(struct|union|enum)\s+(\w+)?\s*\{',x)
        if m:
            if m.group(2): D.setdefault(m.group(2),{})['type']=n
            if m.group(1)=='enum':
                for q in re.findall(r'[{,]\s*(\w+)',strip(x[x.index('{'):])): D.setdefault(q,{})['enumr']=n
            continue
        m=re.match(r'(struct|union)\s+(\w+)\s*;$',x)
        if m: continue
        s=strip(x)
        if '=' in s or re.search(r'\]\s*;$',s) or (not '(' in s):
            m=re.search(r'(\w+)\s*(\[[^\]]*\]\s*)*(=|;$)',s)
            if m: D.setdefault(m.group(1),{}).setdefault('var',n) if '=' not in s else D.setdefault(m.group(1),{}).__setitem__('var',n)
            continue
        m=re.search(r'(\w+)\s*\(',s)
        if m: D.setdefault(m.group(1),{})['proto']=n
    return I,D
@functools.lru_cache(None)
def macros(mod):
    d=[d for d in glob.glob(R+'/src/*/'+mod.split('@')[0]+'.c')][0]
    r=subprocess_run(['gcc','-E','-dM','-x','c++','-nostdinc','-undef','-U__STDC__','-D_WIN32','-D_WIN64','-D_M_X64=100','-D_MSC_VER=1928','-DFT2_BUILD_LIBRARY','-I/root/ftdl/stub','-I'+R+'/include','-I'+os.path.dirname(d),d])
    M={}
    for l in r.splitlines():
        m=re.match(r'#define (\w+)(\([^)]*\))?\s?(.*)',l)
        if m: M[m.group(1)]=(m.group(2) or '',m.group(3))
    return M
def subprocess_run(c):
    import subprocess; return subprocess.run(c,capture_output=True,text=True).stdout
def nws(s): return re.sub(r'\s+','',s)
@functools.lru_cache(None)
def rawmacro(name,args,body):
    for p,s in SRC.items():
        for m in re.finditer(r'^[ \t]*#[ \t]*define[ \t]+'+name+r'\b((?:[^\n]*\\\n)*[^\n]*)',s,re.M):
            t=re.sub(r'/\*.*?\*/',' ',m.group(1),flags=re.S)
            if nws(t.replace('\\\n',''))==nws(args+body):
                L=('#define '+name+t).split('\n'); L=[l.rstrip() for l in L]
                return '\n'.join(L)
    return '#define %s%s %s'%(name,args,body)
@functools.lru_cache(None)
def origdef(name,mod):
    # original text of a function definition, preferring the module's folder
    md=os.path.dirname([d for d in glob.glob(R+'/src/*/'+mod.split('@')[0]+'.c')][0])
    c=[]
    for p,s in SRC.items():
        for m in re.finditer(r'\b'+name+r'\s*\(',s):
            i=m.end(); d=1
            while d and i<len(s): d+=(s[i]=='(')-(s[i]==')'); i+=1
            q=re.match(r'(\s|/\*.*?\*/)*\{',s[i:],re.S)
            if not q: continue
            j=i+q.end(); d=1
            while d and j<len(s):
                if s[j:j+2]=='/*': j=s.index('*/',j)+2; continue
                if s[j] in '"\'':
                    x=s[j]; j+=1
                    while s[j]!=x: j+=2 if s[j]=='\\' else 1
                    j+=1; continue
                d+=(s[j]=='{')-(s[j]=='}'); j+=1
            a=s.rfind('\n',0,m.start())+1
            while True:   # lines of the return type above
                b=s.rfind('\n',0,a-1)+1; l=s[b:a-1].strip()
                if a==0 or not l or l.endswith(('*/','}',';')) or l.startswith('#'): break
                a=b
            pc=s.rfind('*/',0,a); cm=''
            if pc>0 and not s[pc+2:a].strip(): cm=s[s.rfind('/*',0,pc):pc+2]
            c.append((not p.startswith(md+'/'),p,s[a:j],cm))
    c.sort(key=lambda x:x[0]); return c

@functools.lru_cache(None)
def dtext(mod):
    d=[d for d in glob.glob(R+'/src/*/'+mod.split('@')[0]+'.c')][0]
    return subprocess_run(['gcc','-E','-P','-C','-fdirectives-only','-x','c++','-nostdinc','-undef','-U__STDC__','-D_WIN32','-D_WIN64','-D_M_X64=100','-D_MSC_VER=1928','-DFT2_BUILD_LIBRARY','-I/root/ftdl/stub','-I'+R+'/include','-I'+os.path.dirname(d),d])
@functools.lru_cache(None)
def origtext(name,mod):
    s=dtext(mod); best=None
    for m in re.finditer(r'^([ \t]*[^\n#*/]*)\b'+name+r'\s*\(',s,re.M):
        i=m.end(); d=1
        while d and i<len(s): d+=(s[i]=='(')-(s[i]==')'); i+=1
        q=re.match(r'(\s|/\*.*?\*/)*\{',s[i:i+4000],re.S)
        if not q: continue
        j=i+q.end(); d=1
        while d and j<len(s):
            if s[j:j+2]=='/*': j=s.index('*/',j)+2; continue
            if s[j] in '"\'':
                x=s[j]; j+=1
                while s[j]!=x: j+=2 if s[j]=='\\' else 1
                j+=1; continue
            d+=(s[j]=='{')-(s[j]=='}'); j+=1
        a=m.start()
        while True:
            b=s.rfind('\n',0,a-1)+1; l=s[b:a-1].strip()
            if a==0 or not l or l.endswith(('*/','}',';')) or l.startswith('#'): break
            a=b
        best=s[a:j]
    return best
def fields(body):
    out=[]; d=0; st=0
    for i,c in enumerate(body):
        if c in '({[': d+=1
        elif c in ')}]': d-=1
        elif c==';' and d==0:
            x=body[st:i].strip(); st=i+1
            m=re.search(r'\(\s*\*\s*(\w+)\s*\)\s*\(',x)
            if m: out.append(([m.group(1)],x)); continue
            y=re.sub(r'\[[^\]]*\]','',x); parts=y.split(',')
            out.append(([re.search(r'(\w+)\s*$',p).group(1) for p in parts],x))
    return out
_pc=pickle.load(open('/root/ftdl/probe.%s.pkl'%V,'rb')) if os.path.exists('/root/ftdl/probe.%s.pkl'%V) else {}
def probe(mod,recs):
    todo=[r for r in recs if (mod,r) not in _pc]
    if todo:
        I,D=tu(mod); src=open('%s/%s.cpp'%(PP,mod)).read(); L=[]
        meta=[]
        for r in todo:
            x=I[D[r]['type']]; b=x[x.index('{')+1:x.rindex('}')]
            fs=[n for ns,_ in fields(b) for n in ns]; meta.append((r,fs))
            L.append('extern const unsigned int probe_%s[]; const unsigned int probe_%s[] = { %s };'%(r,r,', '.join(['sizeof(%s)'%r]+['offsetof(%s,%s), sizeof(((%s*)0)->%s)'%(r,f,r,f) for f in fs])))
        p='/root/x/ft/probe/p.cpp'; os.makedirs(os.path.dirname(p),exist_ok=True)
        open(p,'w').write(src+'\n#define offsetof(s,m) ((unsigned __int64)&(((s*)0)->m))\n'+'\n'.join(L)); r_=compile_units([p])
        if not r_[p]:
            import common; print(common.run_cl([p],os.path.dirname(p),[])[1][-1500:]); raise SystemExit('probe failed')
        o=Obj(p.replace('.cpp','.obj'))
        for r,fs in meta:
            s=[q for q in o.symbols.values() if 'probe_%s@'%r in q['name'] or q['name']=='probe_%s'%r][0]
            d=o.sections[s['sec']-1]['data'][s['value']:]
            v=[int.from_bytes(d[4*i:4*i+4],'little') for i in range(1+2*len(fs))]
            _pc[(mod,r)]=(v[0],{f:(v[1+2*i],v[2+2*i]) for i,f in enumerate(fs)})
        pickle.dump(_pc,open('/root/ftdl/probe.%s.pkl'%V,'wb'))
    return {r:_pc[(mod,r)] for r in recs}

CRT={'memcpy':'void* memcpy(void* pDest, const void* pSource, unsigned long long nSize)','memset':'void* memset(void* pDest, int nValue, unsigned long long nSize)','memcmp':'int memcmp(const void* pLeft, const void* pRight, unsigned long long nSize)','memmove':'void* memmove(void* pDest, const void* pSource, unsigned long long nSize)','strlen':'unsigned long long strlen(const char* sz)','strcmp':'int strcmp(const char* szLeft, const char* szRight)','strncmp':'int strncmp(const char* szLeft, const char* szRight, unsigned long long nSize)','strncpy':'char* strncpy(char* szDest, const char* szSource, unsigned long long nSize)','qsort':'void qsort(void* pBase, unsigned long long nItems, unsigned long long nSize, int (*pfnCompare)(const void*, const void*))','strstr':'char* strstr(const char* sz, const char* szFind)','strrchr':'char* strrchr(const char* sz, int c)','strcpy':'char* strcpy(char* szDest, const char* szSource)','memchr':'void* memchr(const void* p, int c, unsigned long long nSize)','_BitScanReverse':'unsigned char _BitScanReverse(unsigned long* pIndex, unsigned long nMask)'}
def objfun(name,mod):
    o=Obj('%s/%s.obj'%(OD,mod)); f=[s for s in o.functions() if s['name']==name or s['name'].startswith('?%s@@'%name)][0]
    return o,f
def symmap(va,name,mod):
    o,f=objfun(name,mod); sec=o.sections[f['sec']-1]; size=int(F[va_key(va)]['size']); b=sec['data'][f['value']:f['value']+size]; base=int(va,16)
    A=[(i.address,i.size) for i in md.disasm(b,0)]; M={}
    raw=img.read(base-0x140000000,size)
    for off,idx,kind in sec['relocs']:
        r=off-f['value']
        if not 0<=r<size or not kind.startswith('REL32'): continue
        s=o.symbols[idx]; e=[a+z for a,z in A if a<=r<a+z][0]
        disp=int.from_bytes(raw[r:r+4],'little',signed=True); add=int.from_bytes(b[r:r+4],'little',signed=True)
        M.setdefault(s['name'],set()).add(base+e+disp-add)
    return M
def srcfile(name,mod):
    c=origdef(name,mod); return c[0][1][len(R)+1:] if c else mod
def base(n): return n[1:].split('@')[0] if n.startswith('?') else n

DIFF='// iblis: differs FreeType prototype; this unit spells the record types its own way'
BASEKW=set('if else for while do return switch case default break continue goto sizeof struct union enum typedef static const volatile void int long short char unsigned signed float double inline extern register __int64 goto bool true false nullptr'.split())
def sig2proto(t):
    k=t[:t.index('{')] if '{' in t else t.rstrip(';')
    k=re.sub(r'/\*.*?\*/','',k,flags=re.S); k=re.sub(r'^\s*(?:(?:extern(\s*"C")?|static)\s+)+','',k.strip())
    return re.sub(r'\s*\)$',')',re.sub(r'\(\s+','(',re.sub(r'\s+',' ',k.strip())))
def dedent(t):
    L=t.split('\n'); n=min([len(l)-len(l.lstrip()) for l in L if l.strip()] or [0]); L=[l[n:].rstrip() for l in L]
    o=[]
    for l in L:
        if not l and o and not o[-1]: continue
        o.append(l)
    return '\n'.join(o).strip('\n')
def clean(t):
    # calls that expand to nothing in a release build
    for m in ('FT_TRACE[0-7]','FT_ERROR','FT_MSG'):
        while True:
            q=re.search(r'\b%s\s*\(\s*\('%m,t)
            if not q: break
            i=q.end(); d=2
            while d: d+=(t[i]=='(')-(t[i]==')'); i+=1
            r=re.match(r'[ \t]*;',t[i:]); a=t.rfind('\n',0,q.start())+1
            e=i+(r.end() if r else 0)
            prev=t[:a].rstrip()
            only=not t[a:q.start()].strip()
            lone=prev.endswith((')','else','do')) # the body of an if: keep an empty statement
            if only and not lone:
                n=t.find('\n',e); t=t[:a]+t[n+1:] if n>=0 else t[:a]
            else: t=t[:q.start()]+(';' if r else '')+t[e:]
    t=re.sub(r'\n[ \t]*FT_ASSERT\s*\([^\n]*\);[ \t]*(?=\n)','',t)
    t=re.sub(r'\n[ \t]*FT_UNUSED\s*\(\s*(\w+)\s*\);[ \t]*(?=\n)',r'\n  (void)\1;',t)
    return t
def gen(va,name,mod,desc='',full=(),fullauto=False,inlines=None,ftfile=''):
    I,D=tu(mod); M=macros(mod); sm=symmap(va,name,mod); names={}; data={}
    calls=set()
    o,f=objfun(name,mod); fn={s['name'] for s in o.functions()}
    alls={base(s['name']):s for s in o.symbols.values()}
    crt=set(); funcs={}; datas={}; bad=[]
    for n,a in sm.items():
        b=base(n)
        if n.startswith(('$SG','__real@','__xmm@','??_C@')): continue
        if len(a)!=1: bad.append((n,a)); continue
        a=list(a)[0]
        if b in CRT or b in('_setjmp','longjmp','setjmp'): crt.add(b); continue
        if b in('__security_cookie','__security_check_cookie','__GSHandlerCheck','__chkstk','__imp_'): continue
        x=D.get(b,{})
        if 'def' in x or 'proto' in x: funcs[b]=a
        else: datas[b]=a
    order=[]; inl=[]; used_ids=set(); fieldsu=set(); macs=[]; types={}; enums=set(); errs=set()
    bodies={}
    def scan(txt):
        t=strip(txt)
        for m in re.finditer(r'(->|\.)\s*([A-Za-z_]\w*)',t): fieldsu.add(m.group(2))
        for m in re.finditer(r'\bFT_(?:THROW|ERR)\s*\(\s*(\w+)\s*\)',t): errs.add(m.group(1))
        t=re.sub(r'\bFT_(?:THROW|ERR)\s*\(\s*(\w+)\s*\)','0',t)
        for q in dict.fromkeys(ID.findall(t)): need(q)
    seen=set()
    def need(q):
        if q in seen or q in BASEKW: return
        seen.add(q)
        if q in M:
            a,b=M[q]
            pm=re.search(r'\bFT_(?:THROW|ERR)\s*\(\s*(\w+)\s*\)',b)
            if a and pm:
                ps_=[z.strip() for z in a.strip('()').split(',')]
                if pm.group(1) in ps_:
                    for t_ in [T]+list(bodies.values()):
                        for u in re.finditer(r'\b%s\s*\(([^()]*(?:\([^()]*\)[^()]*)*)\)'%q,t_):
                            g=[z.strip() for z in re.split(r',(?![^(]*\))',u.group(1))]
                            if len(g)==len(ps_): errs.add(g[ps_.index(pm.group(1))])
                    macs.append(q); scan(re.sub(r'FT_(THROW|ERR)\s*\([^)]*\)','0',b)); return
            if re.fullmatch(r'FT_(LOCAL|BASE|EXPORT|CALLBACK)(_DEF)?',q): return
            if q in('FT_THROW','FT_ERR','NULL','offsetof'): 
                if q=='NULL': macs.append(q)
                return
            scan(re.sub(r'#+','',b)); macs.append(q); return
        x=D.get(q)
        if q in CRT: crt.add(q); return
        if x is None: return
        if q in funcs or q==name: return
        if q in datas: return
        if 'def' in x:
            t=clean(origtext(q,mod) or I[x['def']]); bodies[q]=t; scan(t); inl.append((x['def'],q)); return
        if 'enumr' in x: enums.add((x['enumr'],q)); return
        if 'type' in x: types[q]=x['type']; return
        if 'var' in x: bad.append(('var',q)); datas[q]=None
    T=clean(origtext(name,mod)); scan(T)
    for b in funcs:
        x=D[b]; p=sig2proto(I[x.get('def',x.get('proto'))]); [need(q) for q in ID.findall(p) if q!=b and ('type' in D.get(q,{}))]
    vd={}
    for b in list(datas):
        x=D.get(b,{}); 
        if 'var' in x:
            v=re.sub(r'\s+',' ',I[x['var']].split('=')[0].strip().rstrip(';')); v=re.sub(r'^(static|extern) ','',v); v=re.sub(r'\bstatic\b ?','',v); vd[b]=v; [need(q) for q in ID.findall(v) if q!=b]
    # complete the types: fields used, by-value members
    done={}; tix=lambda q:D[q]['type']
    out={}   # item index -> text
    def recname(x):
        m=re.match(r'typedef\s+(?:struct|union)\s+(\w+)?\s*\{',x); 
        if m: return [q.strip() for q in x[x.rindex('}')+1:].rstrip(';').split(',') if '*' not in q][0]
        m=re.match(r'(?:struct|union)\s+(\w+)\s*\{',x); return m.group(1) if m else None
    changed=True
    byval=set()
    alltypes=set(types)
    # names used through pointers only need the tag; a record is completed when one of its fields is used
    def cand_records(ixs): pass
    stack=list(types); compl=set(); fwd=set()
    # which type names appear by value in bodies / sizeof
    txtall='\n'.join([strip(T)]+[strip(b) for b in bodies.values()]+[M[m][1] for m in macs if m in M])
    def wants(q):
        x=I[tix(q)]; r=recname(x)
        if '{' not in x or r is None: return False
        b=x[x.index('{')+1:x.rindex('}')]; fs={n for ns,_ in fields(b) for n in ns}
        if fs&fieldsu: return True
        return bool(re.search(r'\b%s\b(?!\s*\*)\s*(\w+\s*[;,\[=]|\))'%re.escape(q),txtall))
    if fullauto:
        full=set(full)|{recname(I[tix(q)]) for q in types if '{' in I[tix(q)] and re.search(r'\b%s\b(?!\s*\*)\s+(\w+\s*[;,\[=])'%re.escape(q),txtall)}
    seen2=set()
    while stack:
        q=stack.pop()
        if q in seen2: continue
        seen2.add(q); n=tix(q); x=I[n]
        if '{' in x and not re.match(r'(typedef\s+)?enum',x):
            if wants(q) or q in byval or q in full:
                compl.add(n); r=recname(x); b=x[x.index('{')+1:x.rindex('}')]
                keep=[]
                for ns,t in fields(b):
                    if r in full or set(ns)&fieldsu:
                        keep.append((ns,t))
                        for z in ID.findall(strip(t)):
                            if z in D and 'type' in D[z] and z not in ns:
                                if not re.search(r'\b%s\s*\*'%z,t) : byval.add(z); seen2.discard(z)
                                stack.append(z)
                out[n]=(r,x,keep)
            else: fwd.add(n)
        else:
            out[n]=x
            for z in ID.findall(strip(x)):
                if z in D and 'type' in D[z] and z!=q: stack.append(z)
                elif z not in D and re.search(r'struct\s+%s\b'%z,x): pass
            m=re.match(r'typedef\s+(?:const\s+)?struct\s+(\w+)\s*\*',x)
    # typedef struct X_* X: complete X_ when its fields are used
    again=True
    while again:
        again=False
        for n in list(out):
            if isinstance(out[n],str):
                for z in re.findall(r'struct\s+(\w+)',out[n]):
                    if z in D and 'type' in D[z] and D[z]['type'] not in compl and wants(z):
                        stack=[z]; again=True
                        nn=tix(z); x=I[nn]; compl.add(nn); r=recname(x); b=x[x.index('{')+1:x.rindex('}')]; keep=[]
                        st=[]
                        for ns,t in fields(b):
                            if r in full or set(ns)&fieldsu:
                                keep.append((ns,t))
                                for q in ID.findall(strip(t)):
                                    if q in D and 'type' in D[q] and q not in ns: st.append((q,not re.search(r'\b%s\s*\*'%q,t)))
                        out[nn]=(r,x,keep)
                        while st:
                            q,bv=st.pop(); m=tix(q); y=I[m]
                            if bv: byval.add(q)
                            if m in out or m in compl: continue
                            if '{' in y and not re.match(r'(typedef\s+)?enum',y):
                                if bv or wants(q):
                                    compl.add(m); r2=recname(y); b2=y[y.index('{')+1:y.rindex('}')]; k2=[]
                                    for ns,t in fields(b2):
                                        if r2 in full or set(ns)&fieldsu:
                                            k2.append((ns,t))
                                            for q2 in ID.findall(strip(t)):
                                                if q2 in D and 'type' in D[q2] and q2 not in ns: st.append((q2,not re.search(r'\b%s\s*\*'%q2,t)))
                                    out[m]=(r2,y,k2)
                                else: fwd.add(m)
                            else:
                                out[m]=y
                                for q2 in ID.findall(strip(y)):
                                    if q2 in D and 'type' in D[q2] and q2!=q: st.append((q2,False))
    recs=[v[0] for v in out.values() if isinstance(v,tuple)]
    pr=probe(mod,recs)
    def rec(v):
        r,x,keep=v; sz,off=pr[r]; h=x[:x.index('{')].strip(); tail=x[x.rindex('}')+1:].strip()
        if re.search(r'\bunion\b',h): 
            return x
        L=[]; at=0
        for ns,t in keep:
            t=re.sub(r'\s+',' ',t)
            o0=off[ns[0]][0]; e=off[ns[-1]][0]+off[ns[-1]][1]
            if o0>at and r not in full: L.append(('unsigned char  unk0x%03X[0x%X]'%(at,o0-at),at))
            elif o0>at and r in full: pass
            L.append((t,o0)); at=e
        if sz>at and r not in full:
            al=max([off[ns[0]][1] for ns,_ in keep if off[ns[0]][1] in(1,2,4,8)] or [1])
            L.append(('unsigned char  unk0x%03X[0x%X]'%(at,sz-at),at))
        w=max(len(a) for a,_ in L)+1 if L else 0; w=min(w,48)
        return h+'\n{\n'+'\n'.join('  %-*s /* 0x%03X */'%(w,a+';',o) for a,o in L)+'\n}'+(' '+tail if tail!=';' else tail)
    H=[]
    # texts
    et=[]
    for n,q in sorted(enums): pass
    ev={}
    def enumval(n,q):
        x=strip(I[n]); b=x[x.index('{')+1:x.rindex('}')]; v=-1
        for p in b.split(','):
            p=p.strip()
            if not p: continue
            if '=' in p:
                a,c=p.split('=',1)
                try: v=eval(re.sub(r'\b([A-Za-z_]\w*)\b',lambda m:str(ev.get((n,m.group(1)),enumlook(m.group(1)))),c.replace('(FT_Error)','')).replace('UL','').replace('L',''))
                except Exception: return None
                a=a.strip()
            else: a=p; v+=1
            ev[(n,a)]=v
            if a==q: return v
    def enumlook(q):
        x=D.get(q,{}); 
        return enumval(x['enumr'],q) if 'enumr' in x else q
    typetxt=[]
    TT=[]
    idx=sorted(out)
    # forward tags for records left incomplete
    fw=[]
    for n in sorted(fwd-set(out)):
        x=I[n]; r=recname(x); m=re.match(r'(?:typedef\s+)?(struct|union)\s+(\w+)',x)
        tl=re.sub(r'\s+',' ',x[x.rindex('}')+1:].strip().rstrip(';')); fw.append((n,'typedef %s %s  %s;'%(m.group(1),m.group(2),tl) if x.startswith('typedef') and m.group(2)!=r else '%s %s;'%(m.group(1),m.group(2))))
    for n in idx:
        v=out[n]
        if isinstance(v,str): TT.append((n,re.sub(r'\s*\n\s*',' ',v) if not re.match(r'(typedef\s+)?enum',v) else v))
        else: TT.append((n,rec(v)))
    TT+=fw; TT.sort()
    en=[]
    tyidx={n for n,_ in TT}
    for n,q in sorted(enums,key=lambda z:(z[0],enumval(*z) or 0)):
        if n not in tyidx: en.append((q,enumval(n,q)))
    for e in sorted(errs):
        for p in ('FT_Err_','TT_Err_','PS_Err_','CFF_Err_','PSaux_Err_'): 
            if D.get(p+e): en.append(('FT_Err_'+e,enumlook(p+e))); break
    P=[]
    P.append('// FreeType %s%s: %s.%s'%(V,' (%s)'%(ftfile or srcfile(name,mod)),name,(' '+desc) if desc else ''))
    if crt:
        P.append('\n'.join('extern "C" %s;'%CRT[c] for c in sorted(crt)))
    def rmac(m):
        if m=='NULL': return '#define NULL  0'
        t=rawmacro(m,*M[m]); return re.sub(r'\n[ \t]*',lambda k:k.group(0),t)
    def mtext(t):
        q=re.match(r'#define (\w+)\(([^)]*)\)',t)
        if q:
            ps_=[z.strip() for z in q.group(2).split(',')]
            t=re.sub(r'\bFT_(?:THROW|ERR)\s*\(\s*(\w+)\s*\)',lambda k:'FT_Err_'+('##' if k.group(1) in ps_ else '')+k.group(1),t)
        return re.sub(r'\bFT_(?:THROW|ERR)\s*\(\s*(\w+)\s*\)',r'FT_Err_\1',t)
    if macs: P.append('\n'.join(mtext(rmac(m)) for m in macs))
    P.append('\n'.join(t for _,t in TT))
    if en: P.append('enum\n{\n'+',\n'.join('  %s = %s'%(a,hex(b) if b is not None and b>9 else b) for a,b in en)+'\n};')
    ren={}
    pro=[]
    for b,a in sorted(funcs.items(),key=lambda z:z[1]):
        if b==name: ren[b]='sub_%016X'%a; continue
        x=D[b]; p=sig2proto(I[x.get('def',x.get('proto'))]); ren[b]='sub_%016X'%a
        pro.append('// %s\n%s;   // 0x%016X'%(b,re.sub(r'\b%s\b'%b,'sub_%016X'%a,p),a))
    ren[name]='sub_%016X'%int(va,16)
    for b,a in sorted(datas.items(),key=lambda z:z[1] or 0):
        if a is None or b not in vd: bad.append(('data',b,a)); continue
        ren[b]='g_%016X'%a
        pro.append('extern %s;   // 0x%016X'%(re.sub(r'\b%s\b'%b,'g_%016X'%a,vd[b]),a))
    if pro: P.append('\n'.join(pro))
    def rn(t):
        t=mtext(t)
        t=re.sub(r'\bFT_(LOCAL_DEF|BASE_DEF|EXPORT_DEF|CALLBACK_DEF|LOCAL|BASE|EXPORT)\s*\(\s*([^)]*?)\s*\)',r'\2',t)
        h=t.index('{'); hd=re.sub(r'/\*.*?\*/','',t[:h],flags=re.S); hd=re.sub(r'\s+',' ',hd).strip(); hd=re.sub(r'\(\s+','(',re.sub(r'\s+\)',')',hd))
        t=hd+'\n'+t[h:]
        return ID.sub(lambda m:ren.get(m.group(0),m.group(0)),t)
    P=P[:-1]+[P[-1]]
    P=[P[0]]+[ID.sub(lambda m:ren.get(m.group(0),m.group(0)),x) if (x.startswith('#define')) else x for x in P[1:]]
    for n,q in inl:
        t=dedent(bodies[q]); t=rn(t)
        if not re.match(r'\s*static',t): t='static '+t
        P.append(t)
    t=dedent(T); t=re.sub(r'^static\s+','',rn(t))
    P.append('// 0x%016X\n%s'%(int(va,16),t))
    return '\n\n'.join(x for x in P if x)+'\n',bad
if __name__=='__main__':
    t,b=gen(sys.argv[1],sys.argv[2],sys.argv[3]); print(t); print('BAD',b,file=sys.stderr)
