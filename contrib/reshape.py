"""reshape.py: source rewrites that keep the meaning but change the order the compiler works in, on one near miss.

  reshape.py <VA> [file.cpp]    default: work/<VA>/candidate.cpp or the best attempt
  reshape.py <VA> [file.cpp] --keep OUT.cpp    also writes the closest text there

The one that solves most is `wrap`: every call's arguments go through a forceinline forwarder, so they are all worked
out before the call is set up, as they are when the original's own small inline function made the call. It is tried for
all calls together and then with as few as give the same result. The others: the target's body in an inline of its own
(early returns become one result), type checks as `(u ? u->type : 6) == n` and back, ternaries and early returns, `&&`
split into nested ifs and back, and values stored, returned, tested or put in locals through an identity inline.

It is a diagnostic for a function you hold: write the winner out with names that say what the inline is, then judge it with
tools/match.py. Written by 2r-m14k, 2026-12-22.
"""
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from callees import split, judge
WIDE = 'int char short long float double bool __int64 unsigned const wchar_t'.split()

def wrap(s,vs):
    done=[]
    for v in vs:
        m=re.search(r'^((?:extern "C"\s+)?)([^\n;(){}#]*?[\s\*&])(\w+)\(([^;\n{}]*)\)(\s*;[ \t]*//\s*0x0*%s\b[^\n]*(?:\n// iblis: differs[^\n]*)?)'%v,s,re.M)
        if not m or '...' in m[4] or 'virtual' in m[2] or 'operator' in m[2]: continue
        ps=split(m[4]); names=[];out=[];bad=False
        if not ps: continue
        for i,p in enumerate(ps):
            p=re.sub(r'\s*=.*$','',p)
            if '(' in p or '[' in p: bad=True; break
            mm=re.search(r'[\*&\s](\w+)$',p)
            if mm and mm[1] not in WIDE and len(p.split())>1 and not re.match(r'^(const\s+)?(struct|class|enum|unsigned)\s+\w+$',p): p=p[:mm.start(1)]
            names.append('aw%d'%i); out.append(p.strip()+' '+'aw%d'%i)
        if bad: continue
        ret=re.sub(r'__declspec\(\w+\)|\bstatic\b|\binline\b','',m[2]).strip(); n=m[3]
        decl=m[0]
        a=', '.join('static_cast<%s&&>(%s)'%(re.sub(r' aw\d+$','',o),x) if '&&' in o else x for o,x in zip(out,names))
        w='\nstatic __forceinline %s Wr_%s(%s) { %s%s(%s); }'%(ret,n,', '.join(out),'' if ret=='void' else 'return ',n,a)
        head=s[:m.end()]; tail=s[m.end():]
        # the declaration's line ends at a newline; wrap goes after it
        k=tail.find('\n'); tail0,tail1=(tail[:k],tail[k:]) if k>=0 else (tail,'')
        t2,c=re.subn(r'(?<![\w:.>])%s\('%re.escape(n),'Wr_%s('%n,tail1)
        if not c: continue
        s=head+tail0+w+t2; done.append(v)
    return s,done
def match_brace(s,i):
    d=0
    while i<len(s):
        c=s[i]
        if c=='{': d+=1
        elif c=='}':
            d-=1
            if d==0: return i
        i+=1
    return -1
def target(s,V):
    m=re.search(r'//\s*0x0*%s\b[^\n]*\n((?://[^\n]*\n)*)([^\n;{}()]*?[\s\*&])([\w:~]+)\(([^;{}]*?)\)(\s*const)?(\s*noexcept)?\s*\{'%V,s)
    if not m: return None
    o=m.end()-1; c=match_brace(s,o)
    return (m,o,c) if c>0 else None
HU='struct UnitType_any; template<class U> static __forceinline int UnitTypeOf(U* u) { return u ? (int)u->%s : 6; }\n'
VAL='template<class T> static __forceinline T Val_(T v) { return v; }\nstatic __forceinline bool Is_(bool v) { return v; }\n'
def ins(s,h):
    k=0
    for m in re.finditer(r'^\s*#\s*(?:include|define|pragma)[^\n]*\n',s,re.M): k=m.end()
    if not k:
        while s[k:].startswith('// iblis:'): k=s.index('\n',k)+1
    return s[:k]+h+s[k:]
def t_guard(s,V):
    f=None
    def r1(m): nonlocal f; f=m[2]; return 'UnitTypeOf(%s) == %s'%(m[1],m[3])
    def r2(m): nonlocal f; f=m[2]; return 'UnitTypeOf(%s) != %s'%(m[1],m[3])
    t=re.sub(r'(?<![\w!>.])(\w+)\s*&&\s*\1->(type|nType|eType|dwUnitType|unitType|nUnitType|dwType)\s*==\s*(\w+)',r1,s)
    t=re.sub(r'!(\w+)\s*\|\|\s*\1->(type|nType|eType|dwUnitType|unitType|nUnitType|dwType)\s*!=\s*(\w+)',r2,t)
    return ins(t,HU%f) if f else None
def t_unguard(s,V):
    m=re.search(r'inline\s+\w+\s+(\w+)\(([^()]*?[\s\*])(\w+)\)\s*\{\s*(?:return \3\s*\?\s*\3->(\w+)\s*:\s*6;|if\s*\(!\3\)\s*return 6;\s*return \3->(\w+);)\s*\}',s)
    if not m: return None
    n=m[1]; f=m[4] or m[5]
    a=s[:m.end()];b=s[m.end():]
    c=re.sub(r'\b%s\((\w+)\)\s*==\s*(\w+)'%n,r'(\1 && \1->%s == \2)'%f,b); c=re.sub(r'\b%s\((\w+)\)\s*!=\s*(\w+)'%n,r'(!\1 || \1->%s != \2)'%f,c)
    return a+c if c!=b else None
def t_inner(s,V):
    x=target(s,V)
    if not x: return None
    m,o,c=x
    if '::' in m[3] or not m[2].strip(): return None
    ps=split(m[4]); names=[]
    for p in ps:
        if '(' in p or '[' in p: return None
        q=re.search(r'(\w+)$',p)
        if not q or len(re.findall(r'\w+',p))<2: return None
        names.append(q[1])
    if len(set(names))!=len(names): return None
    ret=re.sub(r'__declspec\(\w+\)|\bstatic\b|\bextern "C"','',m[2]).strip()
    inner='static __forceinline %s Body_%s(%s) %s\n'%(ret,m[3],m[4],s[o:c+1])
    call='{ %sBody_%s(%s); }'%('' if ret=='void' else 'return ',m[3],', '.join(names))
    return s[:m.start()]+inner+s[m.start():o]+call+s[c+1:]
def body_sub(s,V,f):
    x=target(s,V)
    if not x: return None
    m,o,c=x; b=s[o:c+1]; n=f(b)
    return s[:o]+n+s[c+1:] if n!=b else None
def t_init(s,V):
    t=body_sub(s,V,lambda b:re.sub(r'(?m)(^|[{;)]\s*)((?:const\s+)?(?:unsigned\s+)?[A-Za-z_][\w:]*(?:\s*\*+\s*|\s+))(\w+)\s*=\s*([^;={}][^;{}]*);',lambda m:m[0] if m[2].split()[0] in('return','else','goto','delete','new','auto') and m[2].split()[0]!='auto' else '%s%s%s = Val_(%s);'%(m[1],m[2],m[3],m[4]),b))
    return ins(t,VAL) if t else None
def t_store(s,V):
    t=body_sub(s,V,lambda b:re.sub(r'(?m)([{;)]\s*|^\s*)(\w+(?:->|\.)[\w.>\-\[\]]+)\s*=\s*([^;={}][^;{}]*);',r'\1\2 = Val_(\3);',b))
    return ins(t,VAL) if t else None
def t_ret(s,V):
    t=body_sub(s,V,lambda b:re.sub(r'\breturn\s+([^;{}]+);',r'return Val_(\1);',b))
    return ins(t,VAL) if t else None
def t_if(s,V):
    def f(b):
        o='';i=0
        for m in re.finditer(r'\bif\s*\(',b):
            if m.start()<i: continue
            j=m.end();d=1
            while j<len(b) and d: d+={'(':1,')':-1}.get(b[j],0); j+=1
            e=b[m.end():j-1]
            if ';' in e or re.search(r'^\s*(auto|const|struct)?\s*\w+[\s\*&]+\w+\s*=[^=]',e): continue
            o+=b[i:m.end()]+'Is_((%s) ? true : false)'%e if 0 else b[i:m.end()]+'Is_(!!(%s))'%e; i=j-1
        return o+b[i:]
    t=body_sub(s,V,f)
    return ins(t,VAL) if t else None
def t_tern(s,V):
    t=re.sub(r'return\s+([^;?{}]+?)\s*\?\s*([^;?:{}]+?)\s*:\s*([^;?:{}]+?);',r'{ if (\1) return \2; return \3; }',s)
    return t if t!=s else None
def t_totern(s,V):
    t=re.sub(r'if\s*\(((?:[^()]|\([^()]*\))*)\)\s*\{?\s*return\s+([^;{}?]+);\s*\}?\s*return\s+([^;{}?]+);',r'return (\1) ? \2 : \3;',s)
    return t if t!=s else None
def t_nobar(s,V):
    t=re.sub(r'(?m)^\s*_ReadWriteBarrier\(\);\n','',s); t=re.sub(r'(?<=[;{}])\s*_ReadWriteBarrier\(\);','',t)
    return t if t!=s else None
def t_inline(s,V):
    t=re.sub(r'(?<!__force)\binline\b','__forceinline',s); return t if t!=s else None
def t_uninline(s,V):
    t=re.sub(r'\b__forceinline\b','inline',s); return t if t!=s else None
def t_split(s,V):   # a && b -> nested ifs, when there is no else
    t=body_sub(s,V,lambda b:re.sub(r'\bif\s*\(((?:[^()&|]|\([^()]*\))+)&&((?:[^()|]|\([^()]*\))+)\)(\s*\{[^{}]*\})(?!\s*else)',r'if (\1) { if (\2)\3 }',b))
    return t
def t_ors(s,V):    # if (a || b) return x; -> two ifs
    return body_sub(s,V,lambda b:re.sub(r'\bif\s*\(((?:[^()&|]|\([^()]*\))+)\|\|((?:[^()&|]|\([^()]*\))+)\)\s*(\{?\s*return[^;]*;\s*\}?)(?!\s*else)',r'if (\1) \3 if (\2) \3',b))
def t_ands(s,V):   # if(a) return x; if(b) return x; -> ||
    return body_sub(s,V,lambda b:re.sub(r'\bif\s*\(((?:[^()&|]|\([^()]*\))+)\)\s*(return[^;]*;)\s*if\s*\(((?:[^()&|]|\([^()]*\))+)\)\s*\2',r'if ((\1) || (\3)) \2',b))
def t_wrap(s,V):
    vs=[x for x in dict.fromkeys(re.findall(r';[ \t]*//\s*0x0*([0-9A-Fa-f]{8,9})\b',s)) if x!=V]
    t,u=wrap(s,vs); return t if u else None
T={k[2:]:v for k,v in list(globals().items()) if k.startswith('t_')}

def rank(r): return ({'EQUAL':0,'INCONSISTENT':1}.get(r[0],2), 999 if r[1] is None or r[0] not in('EQUAL','INCONSISTENT','DIFF') else r[1])

if __name__=='__main__':
    argv=sys.argv[1:]; keep=None
    if '--keep' in argv: i=argv.index('--keep'); keep=os.path.abspath(argv[i+1]); del argv[i:i+2]
    if not argv: sys.exit(__doc__)
    V='%X'%int(argv[0],16)
    s=open([p for p in argv[1:2] or ['work/%s/candidate.cpp'%V,'queue/attempted/%s/best.cpp'%V] if os.path.exists(p)][0]).read()
    base=judge(V,s,'r'); best=(rank(base),s,'as it is'); print('as it is: %s, %s lines differ'%base[:2])
    vs=[x for x in dict.fromkeys(re.findall(r';[ \t]*//\s*0x0*([0-9A-Fa-f]{8,9})\b',s)) if x!=V]
    for n,f in T.items():
        try: t=f(s,V)
        except Exception: t=None
        if not t: continue
        r=judge(V,t,'r'); print('%-9s %s %s'%(n,r[0],'%d lines differ'%r[1] if r[1] is not None else r[2][:120]),flush=True)
        if rank(r)<best[0]: best=(rank(r),t,n)
        if n=='wrap' and rank(r)<rank(base):
            u=wrap(s,vs)[1]; k=rank(r)
            for v in list(u):
                less=[y for y in u if y!=v]
                if not less: break
                t2=wrap(s,less)[0]; r2=rank(judge(V,t2,'r'))
                if r2<=k:
                    u,k=less,r2
                    if r2<=best[0]: best=(r2,t2,'wrap')
            print('          the calls that matter: %s'%', '.join(u))
    print('closest: %s, %d lines differ'%(best[2],best[0][1]))
    if keep: open(keep,'w').write(best[1])
