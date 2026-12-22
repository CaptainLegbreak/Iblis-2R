#!/usr/bin/env python3
"""Put the bodies of solved callees into a near miss: python3 contrib/splice_callees.py <VA>... [--write]

Link-time code generation knew what every direct callee does: which volatile registers it leaves alone, and what it does with
the memory its pointer arguments name. A lone unit knows that only of a body it can see with internal linkage (docs/MATCHING_LESSONS.md,
"What the caller knows about its callee"). This takes each function's closest source (queue/attempted/<VA>/best.cpp, or a .cpp path
after "="), finds the callees that are already solved, copies each one's source into a namespace of its own, and judges the result
with match.py --scratch. A callee whose copy does not compile or does not match by itself is left out and the rest tried again.

Prints the distance and, with --write, leaves an improved source in work/<VA>/spliced.cpp. It claims nothing.
"""
import re,os,sys,subprocess
R=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(R)
BI={'void','int','char','short','long','float','double','bool','const','volatile','unsigned','signed','__int64','wchar_t','int64_t','uint64_t','int32_t','uint32_t','uint8_t','uint16_t','int8_t','int16_t','size_t'}
def solved(va):
    for q in('matched','submitted'):
        p=f'queue/{q}/{va}/candidate.cpp'
        if os.path.exists(p): return open(p,errors='replace').read()
def split(a):
    """parameter list -> [(type, '')] without names, or None"""
    a=a.strip()
    if a in('','void'): return []
    if '...' in a or '(' in a or '[' in a or '=' in a: return None
    out=[];d=0;c=''
    for ch in a+',':
        if ch==',' and d==0: out.append(c.strip()); c=''; continue
        d+=(ch=='<')-(ch=='>'); c+=ch
    r=[]
    for x in out:
        m=re.match(r'^(.*[\s\*&])([A-Za-z_]\w*)$',x)
        if m and m.group(2) not in('int','char','short','long','float','double','bool','const','volatile','unsigned','signed') and re.search(r'[A-Za-z]',m.group(1)) and not re.fullmatch(r'\s*(const|struct|class|union|enum|unsigned|signed|volatile|\s)*',m.group(1)): x=m.group(1).strip()
        elif m and re.fullmatch(r'\s*(unsigned|signed)\s*',m.group(1)) and m.group(2) not in('int','char','short','long'): x=m.group(1).strip()
        r.append((x,''))
    return r
MARK=r'[ \t]*//[ \t]*0x0*(?P<va>[0-9A-Fa-f]{9})[ \t]*$'
BAD=r'(?!.*(?:\b(?:typedef|using|return|define|operator|template|friend|virtual|new|delete|else)\b|\[\[))'
DECL=re.compile(r'^(?P<ind>[ \t]*)'+BAD+r'(?:extern\s+(?:"C"\s+)?)?(?P<st>static\s+)?(?P<ret>(?:[A-Za-z_][\w:<>,\s\*&]*?[\s\*&])??)(?:__fastcall\s+|__cdecl\s+)?(?P<name>~?[A-Za-z_]\w*)\s*\((?P<args>[^()]*)\)\s*(?P<cv>const)?\s*(?:noexcept)?\s*;'+MARK,re.M)
def body(va,src):
    m=re.search(r'^//[ \t]*0x0*'+va+r'[ \t]*\r?\n((?:[ \t]*//.*\n)*)(?P<sig>(?:[^\n;{}]|\n)*?)\{',src,re.M|re.I)
    if not m: return None
    sig=m.group('sig').strip()
    if re.search(r'\b(template|extern|operator)\b',sig) or '<' in sig.split('(')[0]: return None
    n=re.match(r'(?P<ret>(?:.*?[\s\*&])??)(?:__fastcall\s+|__cdecl\s+)?(?P<n>(?:[A-Za-z_]\w*::)*~?[A-Za-z_]\w*)\s*\((?P<a>[^()]*)\)\s*(?P<cv>const)?\s*(noexcept)?\s*(?P<ini>:(?!:).*)?$',sig,re.S)
    if not n or n.group('ini'): return None
    nm=n.group('n'); parts=nm.split('::'); cls=None
    if len(parts)==2: cls=parts[0]
    elif len(parts)>2: return None
    if cls and parts[1]==cls: return None
    if cls and not re.search(r'\b(struct|class|union)\s+'+cls+r'\b[^;(){}]*\{',src): return None
    cp=split(n.group('a').replace('\n',' '))
    if cp is None: return None
    inc=[x.strip() for x in re.findall(r'^[ \t]*#[ \t]*include[^\n]*$',src,re.M)]
    if any('nttea' in x or '/' in x for x in inc): return None
    dirs=re.findall(r'^//[ \t]*iblis:[ \t]*(?!differs)[^\n]*$',src,re.M)
    s0=src[m.start('sig'):]; s0=re.sub(r'^\s*(static\s+)?(__declspec\(noinline\)\s*)?(static\s+)?','',s0)
    # a static method: no this
    stat=bool(cls and re.search(r'\bstatic\b[^;(]*\b'+re.escape(parts[1])+r'\s*\(',src[:m.start()]))
    s=src[:m.start('sig')]+'__declspec(noinline) '+s0
    s=re.sub(r'^[ \t]*#[ \t]*include[^\n]*$','',s,flags=re.M); s=re.sub(r'^//[ \t]*iblis:[ \t]*(?!differs)[^\n]*$','',s,flags=re.M)
    if cls:         # a method's class needs internal linkage; its variables stay outside the unnamed namespace
        s=re.sub(r'^(extern\s+(?!"C")[^\n(){};]*;[^\n]*\n(?:[ \t]*//[ \t]*iblis:[^\n]*\n)?)',lambda k:'}\n'+k.group(1)+'namespace {\n',s,flags=re.M)
        s=re.sub(r'namespace \{\n\}\n','',s); op,cl='{ namespace {','} }'
    else: s=s.replace('__declspec(noinline) '+s0,'static __declspec(noinline) '+s0); op,cl='{','}'
    if not cls: s=re.sub(r'^[^\n;{}/]*(?<![\w:])'+nm+r'\s*\([^;{}]*\)\s*;[^\n]*$','',s,flags=re.M)     # its own earlier declaration would clash
    blk=f"// 0x{va}'s body, in the unit because link-time code generation knew what it does with its arguments and registers\nnamespace callee_{va} {op}\n{s.strip()}\n{cl}\n"
    return inc,dirs,blk,cls,parts[-1],cp,stat
CI={'uint8_t':'unsigned char','uint16_t':'unsigned short','uint32_t':'unsigned int','uint64_t':'unsigned long long','int8_t':'signed char','int16_t':'short','int32_t':'int','int64_t':'long long','size_t':'unsigned long long'}
def ql(t,va):
    t=re.sub(r'\b(\w+_t)\b',lambda k:CI.get(k.group(1),k.group(1)),t)
    return re.sub(r'[A-Za-z_][\w:]*',lambda k: k.group(0) if k.group(0) in BI or '::' in k.group(0) else f'callee_{va}::'+k.group(0),re.sub(r'\b(struct|class|union|enum)\s+','',t))
def splice(s,only=None,maxlen=20000,skip=()):
    inc=[];dirs=[];blocks=[];used=[];info={};ren=[]
    def rep(m):
        va=m.group('va').upper(); keep=m.group(0)
        if (only and va not in only) or va in skip: return keep
        nm=m.group('name'); mem=bool(m.group('ind')) 
        if not m.group('ret').strip() and not nm.startswith('~'): return keep
        if len(re.findall(r'(?<!\w)'+re.escape(nm)+r'\b',s))<2 and not nm.startswith('~'): return keep
        al=split(m.group('args'))
        if al is None: return keep
        if va not in info:
            c=solved(va); info[va]=body(va,c) if c and len(c)<=maxlen else None
            if info[va]:
                b=info[va]; b_used=False
        b=info[va]
        if not b: return keep
        _,_,_,cls,cn,cp,stat=b
        # what the caller passes, in register order
        src=[]
        if mem and not m.group('st'): src.append(('this','this'))
        src+=[(t[0],f'a{i}') for i,t in enumerate(al)]
        want=[] ; 
        if cls and not stat: want.append(cls+'*')
        want+=[p[0] for p in cp]
        if len(src)<len(want): return keep
        ex=[]
        for w,(t,n) in zip(want,src):
            q=ql(w,va); ex.append(n if q==t else f'({q}){n}')
        if cls and not stat: call=f'({ex[0]})->callee_{va}::{cls}::{cn}({", ".join(ex[1:])})'
        elif cls: call=f'callee_{va}::{cls}::{cn}({", ".join(ex)})'
        else: call=f'callee_{va}::{cn}({", ".join(ex)})'
        ret=m.group('ret').strip(); r='' if ret in('void','') else f'return ({ret})'
        pr=', '.join(f'{t[0]} a{i}' for i,t in enumerate(al))
        if va not in used: used.append(va); inc.extend(b[0]); dirs.extend(b[1]); blocks.append(b[2])
        if mem: return f'{m.group("ind")}{m.group("st") or ""}__forceinline {ret} {nm}({pr}){" const" if m.group("cv") else ""} {{ {r}{call}; }}'
        ren.append((nm,'call_'+va))
        return f'__forceinline {ret} call_{va}({pr}) {{ {r}{call}; }}'
    t=DECL.sub(rep,s)
    for a,b in ren: t=re.sub(r'(?<![\w:.>])'+re.escape(a)+r'\b',b,t)
    if not used: return None,[]
    isd=lambda l: re.match(r'//[ \t]*iblis:[ \t]*(?!differs)',l)
    dl=[l for l in t.split('\n') if isd(l)]; t='\n'.join(l for l in t.split('\n') if not isd(l))
    cinc=[x.strip() for x in re.findall(r'^[ \t]*#[ \t]*include[^\n]*$',s,re.M)]
    return '\n'.join(dl+list(dict.fromkeys(cinc+inc)))+'\n'+'\n'.join(blocks)+t,used

def judge(va,f):
    o=subprocess.run([sys.executable,'tools/match.py','0x'+va,'--scratch','--src',f],capture_output=True,text=True).stdout.splitlines()
    o=[l for l in o if 'scratch' not in l and 'bodies not' not in l] or ['?']
    t=o[1].strip() if len(o)>1 else ''
    m=re.search(r'(\d+) byte\(s\) differ',t); q=re.search(r'ours is (\d+) bytes, the original is (\d+)',t)
    return (0 if o[0].startswith(('EQUAL','INCONS')) else int(m[1]) if m else 1000+abs(int(q[1])-int(q[2])) if q else 5000),o[0],t
def one(va,src,tries=5):
    skip={'140BB4BD0'}                      # the allocator getter: its one-time start needs a tolerance only the target gets
    f=f'work/{va}/spliced.cpp'; os.makedirs(os.path.dirname(f),exist_ok=True)
    for _ in range(tries):
        s,u=splice(src,skip=skip)
        if not s: return None
        open(f,'w').write(s); k,h,t=judge(va,f)
        c=re.match(r'(?:helper )?(?:data \S*)?callee_([0-9A-F]{9})::',t)
        n=re.search(r'\((\d+)\): error',t) if h.startswith('COMPILE') else None
        up=re.findall(r'namespace callee_([0-9A-F]{9})','\n'.join(s.split('\n')[:int(n[1])])) if n else []
        if c: skip.add(c[1])
        elif up: skip.add(up[-1])
        else: break
    return k,h,u,t
if __name__=='__main__':
    a=[x for x in sys.argv[1:] if x!='--write']
    if not a: sys.exit(__doc__)
    for x in a:
        va,_,p=x.partition('='); va=va.upper().replace('0X','').lstrip('0')
        p=p or f'queue/attempted/{va}/best.cpp'
        r=one(va,open(p,errors='replace').read())
        if not r: print(va,'no solved callee to put in'); continue
        print(va,r[0],r[1],' '.join(r[2]),'|',r[3][:160],flush=True)
        if '--write' not in sys.argv: os.remove(f'work/{va}/spliced.cpp')
