"""cgen.py: drafts of the C library functions (units with "// iblis: lang:c"): the Debug unit's text, inlined callees in front as static __forceinline, one definition per name."""
import re,gen
MK=re.compile(r'//[ \t]*(0x[0-9A-Fa-f]+)')
def isc(v):
    t=gen.raw(v); return bool(t and re.search(r'^[ \t]*//[ \t]*iblis:[ \t]*lang:c[ \t]*$',t,re.M))
_P={}
def plain(v):
    """can the unit's text go through the C compiler?"""
    if v in _P: return _P[v]
    t=gen.raw(v); ok=False
    if t:
        k=mask(ccode(t)); k=re.sub(r'__declspec\([^)]*\)','',k)
        ok=not re.search(r'::|\btemplate\b|\bclass\b|\bnew\b|\bstatic_cast\b|\breinterpret_cast\b|\boperator\b|\bconst_cast\b|\bnamespace\b|\bthis\b|\w[ ]?&[ ]?\w+[,)]|\bauto\b|\~\w+\(|\bvirtual\b|\bconstexpr\b|extern\s*\{|\busing\b',re.sub(r'\w\s*\(\s*&|, &|\(\s*\w+ & \w+','',k))
    _P[v]=ok; return ok
def ccode(t):
    t=re.sub(r'extern "C"\s*(?!\{)','extern ',t); t=re.sub(r'\bnullptr\b','((void*)0)',t); t=re.sub(r'\bbool\b','unsigned char',t); t=re.sub(r'\btrue\b','1',t); t=re.sub(r'\bfalse\b','0',t)
    tags=set(re.findall(r'^\s*(?:struct|union|enum)\s+(\w+)\b',t,re.M)); td=set()
    for m in re.finditer(r'\btypedef\s+(?:struct|union|enum)\s+(\w+)[^;{]*?\b(\w+)\s*;',t): td.add(m[2])
    for x in sorted(tags-td): 
        m=re.search(r'^\s*(struct|union|enum)\s+'+x+r'\b',t,re.M); t=t[:m.start()]+(f'\ntypedef {m[1]} {x} {x};' if m[1]!='enum' else '')+t[m.start():]
        if m[1]=='enum': t=re.sub(r'\benum\s+'+x+r'\s*\{([^}]*)\}\s*;',lambda q:f'typedef enum {x} {{{q[1]}}} {x};',t,count=1)
    return t
def mask(t):
    """same length, comments / strings blanked"""
    return re.sub(r'/\*.*?\*/|//[^\n]*|"(?:[^"\\\n]|\\.)*"|\'(?:[^\'\\\n]|\\.)*\'',lambda m:re.sub(r'[^\n]',' ',m[0]),t,flags=re.S)
def close(k,i):
    d=0
    for j in range(i,len(k)):
        if k[j] in '{': d+=1
        elif k[j]=='}':
            d-=1
            if d==0: return j
    raise gen.Bad('brace')
KR=re.compile(r'[\w\s\*]*\w\s*\(\s*\w+(?:\s*,\s*\w+)*\s*\)\s*(?!;)[A-Za-z_]')
def chunks(t):
    k=mask(t); i=0; n=len(t); out=[]
    while i<n:
        m=re.compile(r'\s*').match(k,i); 
        j=m.end()
        if j>=n: break
        if k[j]=='#':
            e=j
            while True:
                e=k.find('\n',e); e=n if e<0 else e
                if e<n and t[e-1]=='\\': e+=1; continue
                break
            q=t[j:e].rstrip(); out.append(('pp',q+'\n' if q.endswith('\\') else q,None)); i=e; continue
        # markers above a definition
        pre=[x for x in MK.finditer(t[i:j])]; mk=pre[-1][1] if pre and '\n' in t[i:j][pre[-1].start():] and (i==0 or '\n' in t[i:i+pre[-1].start()]) else None
        p=j; kr=bool(KR.match(k,j))
        while True:
            a=k.find(';',p); b=k.find('{',p)
            if b>=0 and (a<0 or b<a or kr):
                h=k[j:b]; e=close(k,b)
                if ('(' in h and '=' not in h and not re.match(r'\s*(typedef|struct\s+\w*\s*$|union\s+\w*\s*$|enum\s)',h)): out.append(('fn',t[j:e+1],mk,h)); i=e+1; break
                p=e+1; kr=False; continue
            if a<0: raise gen.Bad('chunk')
            e=a+1; r=re.compile(r'[ \t]*//[ \t]*(0x[0-9A-Fa-f]+)[^\n]*').match(t,e); out.append(('decl',t[j:e],r[1] if r else None)); i=r.end() if r else e; break
    return out
def names(c):
    k=mask(c[1]); s=set()
    if c[0]=='pp':
        m=re.match(r'#\s*define\s+(\w+)',c[1]); return {m[1]} if m else {c[1]}
    if c[0]=='fn': return {re.search(r'(\w+)\s*\([^()]*(?:\([^()]*\)[^()]*)*\)\s*$|(\w+)\s*\(',c[3].strip()+' ')[0] and fname(c[3])}
    for m in re.finditer(r'\b(struct|union|enum)\s+(\w+)\s*\{',k): s.add('tag '+m[2])
    for m in re.finditer(r'\benum\b[^{;]*\{([^}]*)\}',k): s|=set(re.findall(r'(?:^|,)\s*(\w+)',m[1]))
    flat=k
    while True:
        x=re.sub(r'\{[^{}]*\}',' ',flat)
        if x==flat: break
        flat=x
    if re.match(r'\s*typedef',flat):
        m=re.search(r'\(\s*(?:\w+\s*(?=[*\s]))?\**\s*(\w+)\s*\)\s*\(',flat)
        if m: s.add(m[1])
        else:
            for y in flat.rstrip(' ;').split(','):
                q=re.search(r'(\w+)\s*(?:\[[^\]]*\]\s*)*$',y)
                if q: s.add(q[1])
    elif '(' in flat.split('=')[0]: s.add(fname(flat))
    else:
        q=re.search(r'(\w+)\s*(?:\[[^\]]*\]\s*)*(?:=.*)?;?\s*$',flat.rstrip(' ;'),re.S)
        if q and q[1] in('enum','struct','union'): q=None
        if q and not re.fullmatch(r'\s*(struct|union|enum)\s+\w+\s*;?\s*',flat): s.add(q[1])
        elif q: s.add('fwd '+q[1])
    return s
def fname(h):
    m=re.search(r'([A-Za-z_]\w*)\s*\(',re.sub(r'__declspec\([^)]*\)|__attribute__\(\(.*?\)\)','',h)); return m[1] if m else '?'
CPPH=dict(cstring='string.h',cstdlib='stdlib.h',cstdint='stdint.h',cstddef='stddef.h',cmath='math.h',cstdio='stdio.h',climits='limits.h',cassert='assert.h',cstdarg='stdarg.h',cctype='ctype.h',ctime='time.h',cfloat='float.h')
class CD:
    def __init__(s,rva,dva,fm,gm,relname,inline,budget=60000):
        s.r,s.d,s.fm,s.gm,s.rn,s.inline=rva,dva,fm,gm,relname,inline; s.out=[]; s.have={}; s.ext={}; s.fail=[]; s.inl=[]; s.used=0; s.budget=budget; s.stack=set(); s.defs={}; s.nn=0; import known; s.kn=set(known.leakof(rva)); s.inc=[]; s.order={}
    def wrap(s,d,n,va,ren,body):
        """the callee's unit types it another way than this one: a converting function between them"""
        def sp(h):
            h=re.sub(r'^\s*(?:(?:static|extern|__forceinline|inline)\s+)*','',mask(h).rstrip(' ;\n')); q=re.match(r'(.*?[\s\*])(\w+)\s*\((.*)\)\s*$',h,re.S)
            if not q: return None
            A=[] if q[3].strip() in('','void') else [gen.param(x) for x in gen.splitargs(q[3])]
            return q[1].strip(),A
        a=sp(d); b=sp(s.sg.get(va,''))
        if not a or not b or any(x[0]=='...' for x in a[1]) or any(not x[1] and False for x in a[1]): return
        w=lambda x:re.sub(r'\s+|\bconst\b','',x)
        if w(a[0])==w(b[0]) and [w(x[0]) for x in a[1]]==[w(x[0]) for x in b[1]]: return
        if any('(*)' in x[0] or '[' in x[0] for x in a[1]): return
        cn=ren[n]; s.nn+=1; wn=f'{n}_c{s.nn}'; ren[n]=wn; k=min(len(a[1]),len(b[1]))
        ar=', '.join([f'a{i}' for i in range(k)]+['0']*(len(b[1])-k))
        body.append(('fn',f"static __forceinline {a[0]} {wn}({', '.join(f'{x[0]} a{i}' for i,x in enumerate(a[1])) or 'void'}) {{ {'' if a[0]=='void' else 'return ' if b[0]!='void' else ''}{'' if a[0]=='void' or b[0]=='void' else '('+a[0]+')'}{cn}({ar});{' return 0;' if b[0]=='void' and a[0]!='void' else ''} }}",None,wn))
    def emit(s,v,root=False,depth=0):
        t=gen.raw(v)
        if t is None: raise gen.Bad('no unit')
        if not isc(v): t=ccode(t)
        s.stack.add(v); C=chunks(t); ren={}; body=[]
        li=max([i for i,c in enumerate(C) if c[0]=='pp' and re.match(r'#\s*include',c[1])]+[-1])
        for ci,c in enumerate(C):
            va=gen.s9(c[2]) if c[2] else None
            if c[0]=='pp':
                q=re.match(r'#\s*include\s*<(\w+)>',c[1])
                if q: 
                    if q[1] in CPPH: c=('pp',f'#include <{CPPH[q[1]]}>',None)
                    else: continue
                if re.match(r'#\s*include',c[1]) or ci<li:
                    if c[1] not in s.inc: s.inc.append(c[1]); s.defs.update({x:'' for x in names(c)}); s.have.update({x:1 for x in names(c)})
                    continue
                if re.match(r'#\s*line',c[1]): continue
            elif c[0]=='fn' and va==v:
                n=fname(c[3]); 
                if root: nn=s.rn(s.r) or f'sub_{s.r.zfill(16)}'; ren[n]=nn; body.append(('fn',c[1],s.r,nn))
                elif s.fm.get(v) in s.kn:
                    m=s.fm[v]; nn=s.rn(m) or f'sub_{m.zfill(16)}'; s.nm=nn; s.csig=c[3]; ren[n]=nn; body.append(('fn','static __declspec(noinline) '+re.sub(r'^\s*(?:static\s+|__forceinline\s+|inline\s+|extern\s+)*','',c[1]),m,nn))
                else: s.nm=n; s.csig=c[3]; body.append(('fn','static __forceinline '+re.sub(r'^\s*(?:static\s+|__forceinline\s+|inline\s+|extern\s+)*','',c[1]),None,n))
                continue
            elif c[0]=='decl' and va:
                k=mask(c[1]); fn='(' in k.split('=')[0] and not re.search(r'\(\s*\*',k); 
                n=fname(k) if fn else (list(names(c)) or ['?'])[0]
                if fn:
                    if va in s.stack: body.append(('decl',c[1],None,n)); continue
                    if va in s.done: ren[n]=s.done[va]; s.wrap(c[1],n,va,ren,body); continue
                    m=s.fm.get(va)
                    if (s.inline(va,depth+1) or m in s.kn) and (isc(va) or plain(va)) and s.used<s.budget and depth<9:
                        s.used+=gen.length(va); 
                        try: s.emit(va,False,depth+1); s.inl.append(va); s.done[va]=s.nm; s.sg[va]=s.csig; ren[n]=s.nm; s.wrap(c[1],n,va,ren,body); continue
                        except (gen.Bad,IndexError) as e: s.fail.append((va,str(e)))
                    nn=(s.rn(m) or f'sub_{m.zfill(16)}') if m else n
                    if re.fullmatch(r'sub_[0-9A-Fa-f]+',n) and not m: nn=n
                    if nn!=n: ren[n]=nn
                    s.ext[nn]=(va,'f'); body.append(('decl',c[1],m,nn)); continue
                m=s.gm.get(va); s.ext[n]=(va,'g'); body.append(('decl',c[1],m,n)); continue
            body.append(c[:3]+(None,))
        # a type, constant or macro of the same name with another text: this unit's gets a suffix
        raw=[re.sub(r'\s+','',x) for k,x,m,n in body]; ch=True
        while ch:
            ch=False
            for (k,x,m,n),z in zip(body,raw):
                if m or n or k=='pp' and not x.startswith('#define'): continue
                w=set(re.findall(r'[A-Za-z_]\w*',x)); via=any(y in ren and re.fullmatch(re.escape(y)+r'_\d+',ren[y]) for y in w)
                for q in names((k,x,m)+((x[:mask(x).find('{')],) if k=='fn' else ())):
                    y=q.split(' ')[-1]
                    if q in s.defs and y not in ren and not q.startswith('fwd') and (s.defs[q]!=z or via): s.nn+=1; ren[y]=f'{y}_{s.nn}'; ch=True
        TY={a:b for a,b in ren.items() if re.fullmatch(re.escape(a)+r'_\d+',b)}
        for (k,x,m,n),z in zip(body,raw):
            if k=='fn' and n and re.search(r'_c\d+$',n): x=re.sub(r'\w+',lambda q:TY.get(q[0],q[0]),x)
            if ren and not (k=='fn' and n and re.search(r'_c\d+$',n)): x=re.sub(r'(?<![\w.>])[A-Za-z_]\w*',lambda q:ren.get(q[0],q[0]),x)
            c=(k,x,m)+((x[:mask(x).find('{')],) if k=='fn' else ()); N=names(c)
            key='pp' if k=='pp' else k
            if k=='decl' and m and '(' in mask(x):
                if m in s.dp and re.match(r'(extern\s+)?void\s+\w+\(',s.out[s.dp[m]]) and not re.match(r'(extern\s+)?void\s+\w+\(',x): s.out[s.dp[m]]=x+f'   // 0x{m.zfill(16)}'; continue
                s.dp.setdefault(m,len(s.out))
            if not n and N and all(q in s.have for q in N) or k=='decl' and N and all(q in s.have for q in N): continue
            if k=='decl' and re.fullmatch(r'\s*(struct|union|enum)\s+\w+\s*;\s*',x) and x in s.have: continue
            for q in N:
                s.have[q]=1
                if q not in s.defs: s.defs[q]=z
            s.have[x]=1
            if k=='fn' and m: s.out.append(f'// 0x{m.zfill(16)}\n'+x)
            else: s.out.append(x+(f'   // 0x{m.zfill(16)}' if m else ''))
        s.stack.discard(v)
    def text(s):
        s.done={}; s.sg={}; s.dp={}; s.emit(s.d,True)
        return '// iblis: lang:c\n'+'\n'.join(s.inc)+'\n\n'+'\n'.join(s.out)+'\n'
