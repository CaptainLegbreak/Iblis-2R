"""Single rewrites for contrib/sweep: each generator takes a source and yields (tag, rewritten source).

statics   an extern global as a static one: the compiler then knows no pointer reaches it, as the link did
params    the type of one parameter or of the result in a callee's declaration
passthru  the target passes its own next parameters on, unseen: the registers already hold them
bodies    the verified body of a callee kept in the unit (for the score only: write it by hand after a hit)
interl    the forms of `count - 1 == 0` after a locked add
alloc     the usual form of the default allocator's first use
adds      operand order and index types; noexc  noexcept and noreturn on callees (both gave nothing on 2026-12-30)
std17, fpfast, tls, ehs   another option line; s17x, s17p  std17 together with the first generators
hoist, unhoist, ltypes, ifs, swaps, quals, loops, once   locals for repeated reads and back, local types, branch order, inline and const
atomics, atmix, caslock, ctorparam, swaphelp   counts as std::atomic with by-value operators, locks through the parameter, a swap helper
nest      two neighbouring fields (pointer and pointer, or pointer and count) as one nested struct read through methods
makeret   `T x;` as `T x = Make_T();` (an inline function that returns a default object) or `T x = T();`
nullpair  default construction through the two-argument constructor given two nulls; condnew  `!p ? nullptr : new` and back
"""
import re
INT=['int','unsigned int','unsigned','short','unsigned short','unsigned char','char','bool','long long','unsigned long long','signed char']
ALT=['int','unsigned int','short','unsigned short','unsigned char','bool','long long']
proto=re.compile(r'^(?P<ind>[ \t]*)(?P<pre>(?:extern |static |virtual |__declspec\([^)]*\) )*)(?P<ret>[A-Za-z_][\w:<>]*(?:[ \t]+[A-Za-z_]\w*)*?[ \t]*[\*&]*[ \t]*)(?P<name>[A-Za-z_]\w*)\((?P<par>[^()]*)\)(?P<tail>[ \t]*(?:const)?;)',re.M)
def statics(s):
    rx=re.compile(r'^extern (?!"C")(?!const\b)(?!.*__declspec)([^(\n]*?\S\s*\*?g_\w+(?:\[(?:\d+|0x[0-9A-Fa-f]+)\])*);',re.M)
    ms=[m for m in rx.finditer(s) if ' const ' not in m.group(1)]
    if ms: 
        yield 'static:all', rx.sub(lambda m:'static '+m.group(1)+';' if ' const ' not in m.group(1) else m.group(0),s)
        if len(ms)>1:
            for m in ms: yield 'static:'+m.group(1)[-24:], s[:m.start()]+'static '+m.group(1)+';'+s[m.end():]
def splitty(p):
    m=re.match(r'^(\s*(?:const )?)(.*?)(\s*\b[A-Za-z_]\w*)?(\s*=.*)?$',p)
    return m
def params(s):
    for m in proto.finditer(s):
        ret=m.group('ret').strip()
        if ret in('return','else','new','delete','typedef','using'): continue
        ps=m.group('par').split(',')
        a=m.start('par')
        for i,p in enumerate(ps):
            q=p.strip()
            t=[x for x in sorted(INT,key=len,reverse=True) if re.match(r'(const )?'+x+r'(\s+\w+)?$',q)]
            if not t: continue
            t=t[0]
            for alt in ALT:
                if alt==t or (t=='unsigned' and alt=='unsigned int'): continue
                np=re.sub(r'\b'+t+r'\b',alt,p,1)
                yield 'par:%s#%d:%s'%(m.group('name'),i,alt), s[:a]+','.join(ps[:i]+[np]+ps[i+1:])+s[m.end('par'):]
        if ret in INT:
            for alt in ALT:
                if alt!=ret: yield 'ret:%s:%s'%(m.group('name'),alt), s[:m.start('ret')]+alt+' '+s[m.start('name'):]
import os
RQ=os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))),'queue')+os.sep
def csrc(k):
    for d in('matched','submitted'):
        p=RQ+d+'/'+k+'/candidate.cpp'
        if os.path.exists(p): return open(p).read()
def bodies(s):
    # keep the verified body of a callee in the unit
    out=[]
    for m in re.finditer(r'^(?P<pre>(?:extern )?)(?P<ret>[A-Za-z_][\w:<> ]*?[ \t\*&]+)(?P<name>[A-Za-z_]\w*)\((?P<par>[^()\n]*(?:\n[^()\n]*)?)\);[ \t]*//[ \t]*0x0*(?P<va>1[0-9A-Fa-f]{8})\b[^\n]*',s,re.M):
        k=m.group('va').upper(); c=csrc(k)
        if not c or len(c)>30000: continue
        d=re.search(r'^//[ \t]*0x0*'+k+r'\b[^\n]*\n(?P<def>(?:template[^\n]*\n)?[^\n;{(]*?\b(?P<fn>[A-Za-z_]\w*)\([^;{]*?\)\s*(?:noexcept\s*)?\{)',c,re.M|re.I)
        if not d or '::' in d.group('def').split('(')[0]: continue
        df=d.group('def'); nd=df
        if 'noinline' not in df: nd='__declspec(noinline) '+re.sub(r'^(inline|extern "C") ','',nd)
        if not re.search(r'\bstatic\b',df): nd='static '+re.sub(r'^static ','',nd)
        fn=d.group('fn')
        c2=c[:d.start('def')]+nd+c[d.end('def'):]
        c2=re.sub(r'^(extern )?([^\n=;{}]*\b'+fn+r'\([^;{}]*\);)',lambda q:'' ,c2[:d.start('def')],flags=re.M)+c2[d.start('def'):]
        inc=''.join(re.findall(r'^#include[^\n]*\n',c2,re.M)); c2=re.sub(r'^#include[^\n]*\n','',c2,flags=re.M)
        inc+=''.join(re.findall(r'^#include[^\n]*\n',s,re.M))
        s0=re.sub(r'^#include[^\n]*\n',lambda q:'\n',s,flags=re.M)
        m2=re.search(re.escape(m.group(0)),s0)
        if not m2: continue
        ns='cb_'+k; nm=m.group('name'); c2=re.sub(r'//[ \t]*0x','// at 0x',c2)
        rep='typedef %s (*%s_t)(%s);\n#define %s ((%s_t)&%s::%s)\n'%(m.group('ret').strip(),ns,m.group('par'),nm,ns,ns,fn)
        yield 'body:'+k, '// top\n'+inc+'namespace '+ns+' {\n'+c2+'\n}\n'+s0[:m2.start()]+rep+s0[m2.end():]
def _match(s,i,o,c):
    d=0
    for k in range(i,len(s)):
        if s[k]==o: d+=1
        elif s[k]==c:
            d-=1
            if d==0: return k
    return -1
def adds(s):
    st=0
    # start at first function body
    ID=r'(?:[A-Za-z_]\w*(?:(?:->|\.)[A-Za-z_]\w*)*)'
    for m in re.finditer(r'(&?)('+ID+r')\[',s):
        a=m.end()-1; b=_match(s,a,'[',']')
        if b<0 or '\n' in s[a:b]: continue
        ln=s[s.rfind('\n',0,m.start())+1:s.find('\n',m.start())]
        if re.match(r'^\s*(extern|static|const|char|int|unsigned|struct|void|float|long|bool|short)\b[^=]*;',ln) and '=' not in ln: continue
        X=m.group(2); Y=s[a+1:b].strip()
        if not Y or re.fullmatch(r'0x[0-9A-Fa-f]+|\d+',Y): continue
        if m.group(1) and s[b+1:b+2] not in '.-[':
            for t in('(%s + (%s))'%(X,Y),'((%s) + %s)'%(Y,X)): yield 'add&:%s[%s]:%s'%(X,Y,t[:12]), s[:m.start()]+t+s[b+1:]
        elif not m.group(1):
            for t in('(*(%s + (%s)))'%(X,Y),'(*((%s) + %s))'%(Y,X)): yield 'add*:%s[%s]:%s'%(X,Y,t[:12]), s[:m.start()]+t+s[b+1:]
        else:
            for t in('(*(%s + (%s)))'%(X,Y),'(*((%s) + %s))'%(Y,X)): yield 'add*:%s[%s]:%s'%(X,Y,t[:12]), s[:m.start(2)]+t+s[b+1:]
    T=r'(?:\([^()\n]*\)|'+ID+r'(?:\([^()\n]*\))?|0x[0-9A-Fa-f]+|\d+)'
    for m in re.finditer(r'(?<![\w.>)\]\*&])('+T+r'(?: \* '+T+r')?) ([+*]) ('+T+r'(?: \* '+T+r')?)(?![\w(\[.])',s):
        if m.group(1)==m.group(3): continue
        yield 'swap:'+m.group(0)[:40], s[:m.start()]+m.group(3)+' '+m.group(2)+' '+m.group(1)+s[m.end():]
    # by-width cast of an index
    for m in re.finditer(r'\[('+ID+r')\]',s):
        for t in('(unsigned int)','(int)','(long long)','(unsigned long long)'):
            yield 'idx:%s:%s@%d'%(m.group(1),t,m.start()), s[:m.start()]+'['+t+m.group(1)+']'+s[m.end():]
def noexc(s):
    ms=[m for m in proto.finditer(s) if m.group('ret').strip() not in('return','else','new','delete','typedef','using') and 'noexcept' not in m.group(0)]
    if not ms: return
    def put(m): return m.group(0).rstrip(';').rstrip()+' noexcept;'
    t=s
    for m in reversed(ms): t=t[:m.start()]+put(m)+t[m.end():]
    yield 'noexcept:all',t
    for m in ms: yield 'noexcept:'+m.group('name'), s[:m.start()]+put(m)+s[m.end():]
    for m in ms:
        if 'virtual' not in m.group('pre') and m.group('ret').strip()=='void': yield 'noreturn:'+m.group('name'), s[:m.start()]+'__declspec(noreturn) '+m.group(0).lstrip()+s[m.end():]
def passthru(s):
    # the target passes one of its own parameters on, unseen: the register already holds it
    va=None
    ms=list(re.finditer(r'^//[ \t]*0x0*1[0-9A-Fa-f]{8}[^\n]*\n(?P<sig>[^\n;{]*?\b(?P<fn>[A-Za-z_][\w:]*)\((?P<par>[^;{]*?)\))\s*(?:const\s*)?(?:noexcept\s*)?(?::[^{]*)?\{',s,re.M))
    if not ms: return
    m=ms[-1]; pars=[p.strip() for p in m.group('par').split(',') if p.strip()]
    if '::' in m.group('fn'): pars=['void* this']+pars
    body0=m.end()
    for q in proto.finditer(s):
        if q.start()>body0: continue
        pp=[p for p in q.group('par').split(',') if p.strip() and p.strip()!='void']
        n=len(pp)+(1 if 'virtual' in q.group('pre') or q.group('ind') else 0)
        if n>=min(4,len(pars)): continue
        for extra in range(1,min(4,len(pars))-n+1):
            add=pars[n:n+extra]
            nm=[]; ty=[]
            for a in add:
                r=re.match(r'^(.*?[\s\*&])([A-Za-z_]\w*)$',a)
                if not r: break
                ty.append(r.group(1).strip()); nm.append(r.group(2))
            if len(nm)!=extra or any(t in('float','double') for t in ty): break
            f=q.group('name'); out=[]; pos=body0; ok=0
            b=s[body0:]; res=''; k=0
            for c in re.finditer(r'\b'+f+r'\(',b):
                e=_match(b,c.end()-1,'(',')')
                if e<0 or c.start()<k: continue
                inner=b[c.end():e]
                res+=b[k:e]+(', ' if inner.strip() else '')+', '.join(nm); k=e; ok+=1
            if not ok: break
            res+=b[k:]
            pre=s[:q.start('par')]+', '.join([p.strip() for p in pp]+['%s x%d'%(t,i) for i,t in enumerate(ty)])+s[q.end('par'):body0]
            yield 'pass:%s+%d'%(f,extra), pre+res
def interl(s):
    n=[0]
    pats=[(r'if \(_InterlockedDecrement\(([^;{}]*?)\) == 0\)',['const long nOld = _InterlockedExchangeAdd(%s, -1); if (nOld - 1 == 0)','if (_InterlockedExchangeAdd(%s, -1) == 1)','const long nLeft = _InterlockedDecrement(%s); if (nLeft == 0)']),
          (r'if \(_InterlockedExchangeAdd\(([^;{}]*?), -1\) == 1\)',['const long nOld = _InterlockedExchangeAdd(%s, -1); if (nOld - 1 == 0)','if (_InterlockedDecrement(%s) == 0)','if (_InterlockedExchangeAdd(%s, -1) - 1 == 0)']),
          (r'if \(_InterlockedExchangeAdd\(([^;{}]*?), -1\) - 1 == 0\)',['const long nOld = _InterlockedExchangeAdd(%s, -1); if (nOld - 1 == 0)','if (_InterlockedExchangeAdd(%s, -1) == 1)']),
          (r'if \(!_InterlockedDecrement\(([^;{}]*?)\)\)',['const long nOld = _InterlockedExchangeAdd(%s, -1); if (nOld - 1 == 0)','if (_InterlockedExchangeAdd(%s, -1) == 1)'])]
    for p,rs in pats:
        for m in re.finditer(p,s):
            for k,r in enumerate(rs):
                t=r%m.group(1); 
                if ';' in t: t='{ '+t; # needs closing: only when the if body is a single statement or block at line level
                if t.startswith('{ '):
                    # close after the statement
                    j=m.end(); q=re.match(r'\s*',s[j:]); a=j+q.end()
                    if s[a]=='{': e=_match(s,a,'{','}')+1
                    else: e=s.find(';',a)+1
                    if e<=0: continue
                    yield 'dec%d@%d'%(k,m.start()), s[:m.start()]+t+s[m.end():e]+' }'+s[e:]
                else: yield 'dec%d@%d'%(k,m.start()), s[:m.start()]+t+s[m.end():]
    # all at once
    t=re.sub(pats[0][0],r'if (long nOldW = _InterlockedExchangeAdd(\1, -1); nOldW - 1 == 0)',s)
def alloc(s):
    m=re.search(r'extern (?P<t>[^\n;]*?)\*\s*(?P<n>g_\w+);[^\n]*0x0*141E3F510',s); d=re.search(r'extern (?P<t>[^\n;]*?)\s(?P<n>g_\w+);[^\n]*0x0*141E3F448',s); c=re.search(r'extern (?P<t>[^\n;]*?)\s(?P<n>g_\w+)(\[\d*\])?;[^\n]*0x0*14169B820',s)
    f=re.search(r'^[^\n;{}]*\b(\w*GetAllocator\w*)\(\)\s*\{',s,re.M)
    if not(m and d and c and f): return
    e=_match(s,f.end()-1,'{','}'); 
    body='{ if (!%s) { %s.pVtbl = %s; %s = reinterpret_cast<%s*>(&%s); } return %s; }'%(m['n'],d['n'],c['n'],m['n'],m['t'].strip(),d['n'],m['n'])
    t=s[:f.end()-1]+body+s[e+1:]
    st=lambda x: re.sub(r'^extern ([^\n;]*(?:'+m['n']+'|'+d['n']+r');)',r'static \1',x,flags=re.M)
    yield 'alloc:std',t; yield 'alloc:static',st(s); yield 'alloc:both',st(t)
def std17(s):
    if re.search(r'^// iblis: *(lang|c)\b',s[:600],re.M) or 'language C' in s[:600]: return
    if 'std:c++17' in s[:400]:
        yield 'nostd17', re.sub(r'^// iblis: std:c\+\+17[^\n]*\n','',s,1,re.M)
    else: yield 'std17','// iblis: std:c++17\n'+s
def fpfast(s):
    if 'float' in s and 'fp:fast' not in s: yield 'fpfast','// iblis: fp:fast\n'+s
def tls(s):
    if 'tls:exe' not in s and not re.search(r'^// iblis: *(lang|c)\b',s[:600],re.M): yield 'tls','// iblis: tls:exe\n'+s
def ehs(s):
    if 'iblis: eh:' not in s and not re.search(r'^// iblis: *(lang|c)\b',s[:600],re.M):
        for e in('eh:sc','eh:a'): yield e,'// iblis: '+e+'\n'+s
def _x(s0,gs):
    for tag0,s in list(std17(s0)):
        for g in gs:
            for tag,t in globals()[g](s): yield tag0+'+'+tag,t
def s17x(s): yield from _x(s,['statics','interl','alloc','passthru','bodies'])
def s17p(s): yield from _x(s,['params'])

def stripped(s):
    t=re.sub(r'\b__restrict\b ?','',s)
    t=re.sub(r'^.*#pragma intrinsic\(_ReadWriteBarrier\).*\n','',t,flags=re.M)
    t=re.sub(r'^.*void _ReadWriteBarrier\(void\);.*\n|^.*void _ReadWriteBarrier\(\);.*\n','',t,flags=re.M)
    t=re.sub(r'\b_ReadWriteBarrier\(\);','',t)
    t=re.sub(r'\bVanishingLoop\w*\([^()]*\);','',t)
    return t
def strip(s):
    t=stripped(s); v=re.sub(r'\bvolatile ?','',t)
    L=[]
    if t!=s: L.append(('strip',t))
    if v!=t: L.append(('stripv',v))
    if not L: return
    for n,u in L:
        yield n,u
        for g in ('statics','std17','interl','alloc','passthru','bodies','noexc'):
            for tag,x in globals()[g](u): yield n+'+'+tag,x
        for tag,x in statics(u):
            if tag.endswith('all'):
                for tg,y in std17(x): yield n+'+static:all+'+tg,y

def _close(s,i,o='(',c=')'):
    d=0; n=len(s)
    while i<n:
        ch=s[i]
        if ch=='"' or ch=="'":
            q=ch; i+=1
            while i<n and s[i]!=q: i+= 2 if s[i]=='\\' else 1
        elif ch==o: d+=1
        elif ch==c:
            d-=1
            if d==0: return i
        i+=1
    return -1
def _stmt_end(s,i):
    # end (exclusive) of the statement starting at i
    m=re.match(r'\s*',s[i:]); j=i+m.end()
    if s[j]=='{': return _close(s,j,'{','}')+1
    m=re.match(r'(if|for|while|switch)\b\s*(constexpr\s*)?',s[j:])
    if m:
        k=j+m.end()
        if s[k]!='(': return -1
        e=_close(s,k)
        if e<0: return -1
        r=_stmt_end(s,e+1)
        if m.group(1)=='if':
            q=re.match(r'\s*else\b',s[r:])
            if q: r=_stmt_end(s,r+q.end())
        return r
    if s[j:j+2]=='do': return -1
    d=0
    while j<len(s):
        if s[j] in '({[': d+=1
        elif s[j] in ')}]': d-=1
        elif s[j]==';' and d==0: return j+1
        j+=1
    return -1
def _loops1(s):
    for m in re.finditer(r'\b(for|while)\s*\(',s):
        p=m.end()-1; e=_close(s,p)
        if e<0: continue
        if m.group(1)=='while' and re.match(r'\s*;',s[e+1:]) : continue   # do-while tail or empty
        try: b=_stmt_end(s,e+1)
        except IndexError: continue
        if b<0: continue
        head=s[p+1:e]; body=s[e+1:b].strip()
        if m.group(1)=='for':
            parts=[];d=0;c=''
            for ch in head:
                if ch in '([{': d+=1
                if ch in ')]}': d-=1
                if ch==';' and d==0: parts.append(c.strip()); c=''
                else: c+=ch
            parts.append(c.strip())
            if len(parts)!=3: continue
            ini,cond,inc=parts
        else: ini,cond,inc='',head.strip(),''
        cont=re.search(r'\bcontinue\b',body)
        decl=re.match(r'(?:const )?[\w:<>]+\s*\*?\s*(?:const )?\w+\s*=',cond) and not re.match(r'\w+\s*=[^=]',cond)
        n=len(s[:m.start()].split('\n')); I=ini+';' if ini else ''; N=inc+';' if inc else ''
        out=[]
        if not decl:
            if not (cont and inc):
                if cond: out.append(('ifdo','{ %s if (%s) { do { %s %s } while (%s); } }'%(I,cond,body,N,cond)))
                if m.group(1)=='for': out.append(('while','{ %s while (%s) { %s %s } }'%(I,cond or 'true',body,N)))
                if cond: out.append(('brk','{ %s for (;;) { if (!(%s)) break; %s %s } }'%(I,cond,body,N)))
                if cond: out.append(('do','{ %s do { %s %s } while (%s); }'%(I,body,N,cond)))
            if m.group(1)=='while': out.append(('for','for (; %s;) %s'%(cond,body)))
        for t,x in out: yield 'loop:%d:%s'%(n,t),m.start(),b,x
def loops(s):
    L=list(_loops1(s))
    for t,a,b,x in L: yield t,s[:a]+x+s[b:]
    for a in range(len(L)):
        if len(L)>24: break
        for c in range(a+1,len(L)):
            A,C=L[a],L[c]
            if A[2]<=C[1]: yield A[0]+'+'+C[0], s[:A[1]]+A[3]+s[A[2]:C[1]]+C[3]+s[C[2]:]
def brkdo(s):
    # do { if (!c) break; ... } while (d)   ->  while (c) { ... ; if (!d) break; }
    for m in re.finditer(r'\bdo\b\s*\{',s):
        e=_close(s,m.end()-1,'{','}')
        q=re.match(r'\s*while\s*\(',s[e+1:])
        if e<0 or not q: continue
        c=_close(s,e+q.end()); cond=s[e+1+q.end():c]; body=s[m.end():e]
        n=len(s[:m.start()].split('\n'))
        if re.search(r'\bcontinue\b',body): continue
        yield 'do:%d:while'%n, s[:m.start()]+'while (%s) {%s}'%(cond,body)+s[c+2:]
        yield 'do:%d:brk'%n, s[:m.start()]+'for (;;) {%s if (!(%s)) break; }'%(body,cond)+s[c+2:]

_KW={'if','for','while','switch','return','sizeof','D2_ASSERT','static_cast','reinterpret_cast','const_cast','defined','alignof','decltype'}
def _bodyspan(s):
    # from the marker of the target to the end
    m=[x for x in re.finditer(r'^// 0x[0-9A-Fa-f]{16}\s*$',s,re.M)]
    return m[-1].start() if m else 0
def hoist(s):
    a0=0
    rx=re.compile(r'^([ \t]+)([^\n;{}]*;|if \([^\n]*\)|[^\n;{}]*)$',re.M)
    n=0
    for m in re.finditer(r'\b([A-Za-z_][\w:]*)(<[\w:, \*]+>)?\(',s):
        if m.group(1) in _KW: continue
        ls=s.rfind('\n',0,m.start())+1; le=s.find('\n',m.start()); line=s[ls:le]
        if not re.match(r'[ \t]+(return\b|if \(|[\w\*]+[^;]*=|[A-Za-z_][\w:>\.\-]*\(|\*)',line): continue
        if re.match(r'\s*(else|for|while|case|D2_ASSERT|virtual|static|inline|extern|template|using|struct)',line): continue
        e=_close(s,m.end()-1)
        if e<0 or e>le: continue
        pre=s[ls:m.start()]
        if pre.count('(')<=pre.count(')'): continue     # must be nested in a call or condition
        if '&&' in pre or '||' in pre or '?' in pre: continue
        call=s[m.start():e+1]; n+=1
        if n>40: break
        ind=re.match(r'[ \t]+',line).group(0)
        t='pT%d_'%n
        # previous line must end a statement or open a block
        pv=s[:ls].rstrip()
        if not pv or pv[-1] not in ';{}': continue
        yield 'hoist:%d:%s'%(s.count('\n',0,ls)+1,m.group(1)[-20:]), s[:ls]+ind+'auto '+t+' = '+call+';\n'+pre+t+s[e+1:]
def unhoist(s):
    for m in re.finditer(r'^([ \t]+)(?:const )?[\w:<>]+(?: const)?[ \t]*[\*&]*[ \t]*(?:const )?(\w+) = ([^\n;]*\([^\n;]*\));\n',s,re.M):
        v,x=m.group(2),m.group(3)
        rest=s[m.end():]
        # scope: until the closing brace of this block
        d=0;k=0
        while k<len(rest):
            if rest[k]=='{': d+=1
            if rest[k]=='}':
                d-=1
                if d<0: break
            k+=1
        sc=rest[:k]; u=[q for q in re.finditer(r'\b%s\b'%re.escape(v),sc)]
        if len(u)!=1: continue
        q=u[0]
        yield 'unhoist:%d:%s'%(s.count('\n',0,m.start())+1,v), s[:m.start()]+sc[:q.start()]+x+sc[q.end():]+rest[k:]
def hoist17(s):
    t='// iblis: std:c++17\n'+s if 'std:c++17' not in s else s
    if t==s: return
    for g in (hoist,unhoist):
        for tg,x in g(t): yield 'std17+'+tg,x

_IT=r'(?:unsigned int|unsigned long long|unsigned long|unsigned short|unsigned char|signed char|long long|unsigned|int|long|short|char|bool)'
def ltypes(s):
    # types of integer locals, of the parameters and results of functions defined here
    alts={'int':['unsigned int','long long','short'],'unsigned int':['int','unsigned long long','unsigned long'],'unsigned':['int','unsigned long long'],
          'unsigned short':['int','short','unsigned int'],'short':['int','unsigned short'],'unsigned char':['int','char','bool','unsigned int'],'char':['unsigned char','int'],
          'bool':['int','unsigned char'],'long long':['unsigned long long','int'],'unsigned long long':['long long','unsigned int','int'],'long':['int','unsigned long'],'unsigned long':['unsigned int','long']}
    n=0
    # locals
    for m in re.finditer(r'^([ \t]+)((?:const |static )?)(%s)( (?:const )?\w+(?: = |;|\())'%_IT,s,re.M):
        # skip struct fields: must be inside a function body: crude test, next lines / '=' present
        if m.group(4).endswith(';') and re.search(r'//\s*0x',s[m.end():m.end()+60].split('\n')[0]): continue
        for a in alts.get(m.group(3),[]):
            n+=1; yield 'lt:%d:%s'%(s.count('\n',0,m.start())+1,a), s[:m.start(3)]+a+s[m.end(3):]
    # inline functions defined here
    for m in re.finditer(r'^[ \t]*((?:static |inline |__forceinline |constexpr )+)([\w:<>\*& ]*?[\w>\*&])\s*\b(\w+)\(([^()\n]*)\)\s*(?:const\s*)?(?:noexcept\s*)?\s*(?=\{|\n[ \t]*\{)',s,re.M):
        r=m.group(2).strip()
        if r in alts:
            for a in alts[r]: yield 'rt:%s:%s'%(m.group(3)[-24:],a), s[:m.start(2)]+a+' '+s[m.start(3):]
        ps=m.group(4).split(',')
        for i,p in enumerate(ps):
            q=re.match(r'(\s*(?:const )?)(%s)(\s+\w+)$'%_IT,p)
            if q and q.group(2) in alts:
                for a in alts[q.group(2)]:
                    np=ps[:i]+[q.group(1)+a+q.group(3)]+ps[i+1:]
                    yield 'pt:%s#%d:%s'%(m.group(3)[-24:],i,a), s[:m.start(4)]+','.join(np)+s[m.end(4):]
def _neg(c):
    c=c.strip()
    if re.match(r'^!\s*[\w:\.\->\[\]]+(\([^()]*\))?$',c): return c[1:].strip()
    m=re.match(r'^([^&|<>=!?]+?)\s*(==|!=|<=|>=|<|>)\s*([^&|<>=!?]+)$',c)
    if m: return m.group(1)+' '+{'==':'!=','!=':'==','<':'>=','>=':'<','>':'<=','<=':'>'}[m.group(2)]+' '+m.group(3)
    return '!(%s)'%c
def ifs(s):
    for m in re.finditer(r'^([ \t]*)(else )?if \(',s,re.M):
        p=m.end()-1; e=_close(s,p)
        if e<0: continue
        c=s[p+1:e]
        if re.match(r'(?:const )?[\w:<>]+\s*[\*&]*\s*(?:const )?\w+\s*=[^=]',c) and not re.match(r'\w+\s*=[^=]',c): continue
        try: b=_stmt_end(s,e+1)
        except IndexError: continue
        if b<0: continue
        th0=s[e+1:]; m2=re.match(r'\s*',th0)
        # split then / else
        try:
            t0=e+1
            j=t0+m2.end()
            if s[j]=='{': te=_close(s,j,'{','}')+1
            else:
                k=re.match(r'(if|for|while|switch)\b',s[j:])
                te=_stmt_end(s,t0) if k else s.index(';',j)+1
        except Exception: continue
        q=re.match(r'\s*else\b',s[te:]); L=s.count('\n',0,m.start())+1; pre=m.group(1)+(m.group(2) or '')
        if q:
            try: ee=_stmt_end(s,te+q.end())
            except IndexError: continue
            if ee<0: continue
            A=s[t0:te].strip(); B=s[te+q.end():ee].strip()
            if B.startswith('if'): B='{ '+B+' }'
            if A[0]!='{': A='{ '+A+' }'
            yield 'if:%d:flip'%L, s[:m.start()]+pre+'if ('+_neg(c)+') '+B+' else '+A+s[ee:]
        else:
            A=s[t0:te].strip()
            # if (c) return x;  rest-until-close   ->  if (!c) { rest } return x
            r=re.match(r'^\{?\s*(return[^;]*;)\s*\}?$',A)
            if r and not m.group(2):
                d=0;k=te
                while k<len(s):
                    if s[k]=='{': d+=1
                    if s[k]=='}':
                        d-=1
                        if d<0: break
                    k+=1
                rest=s[te:k]
                if rest.strip(): yield 'if:%d:nest'%L, s[:m.start()]+pre+'if ('+_neg(c)+')\n{'+rest+'}\n'+r.group(1)+'\n'+s[k:]
            # if (a && b) X -> if (a) if (b) X
            if '&&' in c and '||' not in c:
                d=0
                for k in range(len(c)-1):
                    if c[k] in '([{': d+=1
                    elif c[k] in ')]}': d-=1
                    elif d==0 and c[k:k+2]=='&&':
                        yield 'if:%d:split'%L, s[:m.start()]+pre+'if ('+c[:k].strip()+') { if ('+c[k+2:].strip()+') '+A+' }'+s[te:]
                        break
            if '||' in c and r:
                d=0
                for k in range(len(c)-1):
                    if c[k] in '([{': d+=1
                    elif c[k] in ')]}': d-=1
                    elif d==0 and c[k:k+2]=='||':
                        yield 'if:%d:orsplit'%L, s[:m.start()]+pre+'if ('+c[:k].strip()+') '+A+' if ('+c[k+2:].strip()+') '+A+s[te:]
                        break
    for m in re.finditer(r'^([ \t]*)return ([^;?\n]+?) \? ([^;:?\n]+) : ([^;?\n]+);',s,re.M):
        L=s.count('\n',0,m.start())+1; a,c,x,y=m.groups()
        yield 'ret:%d:if'%L, s[:m.start()]+'%s{ if (%s) return %s; return %s; }'%(a,c,x,y)+s[m.end():]
        yield 'ret:%d:nif'%L, s[:m.start()]+'%s{ if (%s) return %s; return %s; }'%(a,_neg(c),y,x)+s[m.end():]
        yield 'ret:%d:swap'%L, s[:m.start()]+'%sreturn %s ? %s : %s;'%(a,_neg(c),y,x)+s[m.end():]
    for m in re.finditer(r'if \(([^\n]*)\)\s*\n?\s*\{?\s*return ([^;\n]+);\s*\}?\s*\n\s*return ([^;\n]+);',s):
        if m.group(1).count('(')!=m.group(1).count(')'): continue
        L=s.count('\n',0,m.start())+1
        yield 'ret:%d:tern'%L, s[:m.start()]+'return %s ? %s : %s;'%m.groups()+s[m.end():]
        yield 'ret:%d:ntern'%L, s[:m.start()]+'return %s ? %s : %s;'%(_neg(m.group(1)),m.group(3),m.group(2))+s[m.end():]
def swaps(s):
    # adjacent one-line statements inside function bodies change places
    ln=s.split('\n'); st=re.compile(r'^([ \t]+)(?!return|break|continue|case|default|goto|public|private|virtual|static|extern|typedef|using|else|//|#|if|for|while|do\b)[^/\n{}]*;\s*(//.*)?$')
    b0=0
    for i in range(len(ln)-1):
        a,b=st.match(ln[i]),st.match(ln[i+1])
        if not a or not b or a.group(1)!=b.group(1): continue
        if re.search(r'//\s*0x',ln[i]) or re.search(r'//\s*0x',ln[i+1]): continue
        d=re.match(r'^\s+(?:const )?[\w:<>]+[ \*&]+(?:const )?(\w+)\s*(=|;|\()',ln[i])
        if d and re.search(r'\b%s\b'%d.group(1),ln[i+1]): continue
        x=ln[:i]+[ln[i+1],ln[i]]+ln[i+2:]
        yield 'swap:%d'%(i+1),'\n'.join(x)
def quals(s):
    if '__forceinline' in s: yield 'q:inline',s.replace('__forceinline','inline')
    if re.search(r'(?<!_)\binline\b',s): yield 'q:force',re.sub(r'(?<!_)\binline\b','__forceinline',s)
    for m in re.finditer(r'^([ \t]+)const ((?!char\b)[\w:<> ]+[\*&]* ?\w+ = )',s,re.M): yield 'q:noconst:%d'%(s.count('\n',0,m.start())+1), s[:m.start()]+m.group(1)+m.group(2)+s[m.end():]
    for m in re.finditer(r'^([ \t]+)((?:%s) \w+ = [^;\n]*;)'%_IT,s,re.M): yield 'q:const:%d'%(s.count('\n',0,m.start())+1), s[:m.start()]+m.group(1)+'const '+m.group(2)+s[m.end():]

ONCE='for (int nOnce = 1; nOnce; --nOnce) {}'
def bar2loop(s):
    t=re.sub(r'\b_ReadWriteBarrier\(\);|\b_ReadBarrier\(\);',ONCE,s); 
    if t==s: return
    t=re.sub(r'^.*#pragma intrinsic\(_Read(?:Write)?Barrier\).*\n','',t,flags=re.M)
    t=re.sub(r'^.*void _Read(?:Write)?Barrier\((?:void)?\);.*\n','',t,flags=re.M)
    t=re.sub(r'^(extern "C" void )'+re.escape(ONCE)+r'.*\n','',t,flags=re.M)
    yield 'b2l:all',t
    ms=[m.start() for m in re.finditer(re.escape(ONCE),t)]
    for i in range(len(ms)):
        yield 'b2l:only%d'%i, ''.join(t[(ms[j-1]+len(ONCE)) if j else 0:ms[j]]+(ONCE if j==i else '') for j in range(len(ms)))+t[ms[-1]+len(ONCE):]
        yield 'b2l:not%d'%i, ''.join(t[(ms[j-1]+len(ONCE)) if j else 0:ms[j]]+(ONCE if j!=i else '') for j in range(len(ms)))+t[ms[-1]+len(ONCE):]
    yield 'b2l:none', t.replace(ONCE,'')
def once(s):
    # an empty loop at every place between statements in every function body of the unit
    ln=s.split('\n'); n=0
    d=0; infn=False
    for i in range(len(ln)):
        l=ln[i]
        if re.search(r'//\s*0x[0-9A-F]{3,}\s*$',l) and l.strip().endswith(';')==False: pass
        prev=ln[i-1].strip() if i else ''
        if not re.match(r'^[ \t]+\S',l) and l.strip()!='}' : continue
        st=l.strip()
        if st.startswith(('//','#','public','private','case','default','else','{',':','virtual','static','typedef','struct','extern','template','enum','union')): continue
        if not prev or not (prev.endswith((';','{','}')) or re.search(r'[;{}]\s*//',prev)): continue
        if re.search(r'^\s*(?:struct|enum|union|class)\b',prev): continue
        if re.search(r';\s*//\s*0x',prev) and re.search(r';\s*//\s*0x',l): continue
        # must be inside a function body: some enclosing '{' line whose opener has ')' before
        k=i-1; dep=0; ok=False
        while k>=0 and i-k<400:
            t=re.sub(r'"[^"\n]*"|//.*','',ln[k])
            for ch in reversed(t):
                if ch=='}': dep+=1
                elif ch=='{':
                    if dep: dep-=1
                    else:
                        o=t[:t.rindex('{')].strip() or (ln[k-1].strip() if k else '')
                        o=re.sub(r'//.*','',o).strip()
                        ok=bool(re.search(r'\)\s*(const|noexcept|override)?$|^else$|^do$|\)\s*:.*$|^\{?$',o)) and not re.match(r'(struct|class|union|namespace|enum)\b',o)
                        k=-1; break
            k-=1
        if not ok: continue
        n+=1
        if n>140: break
        yield 'once:%d'%(i+1),'\n'.join(ln[:i]+['    '+ONCE]+ln[i:])

# atomics: the interlocked intrinsics as std::atomic operators, whose by-value results leave a dead stack slot
def _args(s,i):
    # s[i]=='(' -> (end, [args])
    d=0; a=[]; st=i+1
    for k in range(i,len(s)):
        c=s[k]
        if c in '([{': d+=1
        elif c in ')]}':
            d-=1
            if d==0: a.append(s[st:k]); return k,a
        elif c==',' and d==1: a.append(s[st:k]); st=k+1
    return None,a
def _atomrep(s,inc,dec,ty,which=None):
    out=[]; i=0; n=0
    for m in re.finditer(r'\b_Interlocked(ExchangeAdd|Increment|Decrement)\s*\(|(?<=[\w\])])(\.|->)fetch_(add|sub)\s*\(',s):
        if m.start()<i: continue
        k,a=_args(s,m.end()-1)
        if k is None: continue
        if m.group(1):
            p=a[0].strip()
            if re.search(r'volatile|^long',p) and re.search(r'\*\s*\w*$',p) and not p.startswith('(') and not p.startswith('&'): continue
            if m.group(1)=='ExchangeAdd':
                if len(a)<2: continue
                v=a[1].strip(); sg={'1':1,'-1':-1}.get(v)
                if sg is None: continue
                pre=False
            else: sg=1 if m.group(1)=='Increment' else -1; pre=True
            X='(*(std::atomic<%s>*)(%s))'%(ty,p); st=m.start()
        else:
            v=a[0].strip()
            if v not in('1','1u','1L'): continue
            sg=1 if m.group(3)=='add' else -1; pre=False
            # the object expression in front
            j=m.start(); d=0
            while j>0 and (s[j-1].isalnum() or s[j-1] in '_.>-)]' or d or s[j-1] in '(['):
                c=s[j-1]
                if c in ')]': d+=1
                elif c in '([':
                    if d==0: break
                    d-=1
                j-=1
            o=s[j:m.start()]; X='('+('*' if m.group(2)=='->' else '')+o+')'; st=j
            if st<i: continue
        n+=1
        if which is not None and n-1!=which: continue
        stmt=s[k+1:k+2]==';' and re.search(r'[;{})]\s*$',s[:st]) is not None
        op='++' if sg>0 else '--'
        mode=inc if sg>0 else dec
        if pre and not stmt:
            r='(%s%s)'%(op,X) if mode=='pre' else '(%s%s %s 1)'%(X,op,'+' if sg>0 else '-')
        elif stmt: r='%s%s'%(op,X) if mode=='pre' else '%s%s'%(X,op)
        else: r='(%s%s)'%(X,op) if mode=='post' else '((%s%s) %s 1)'%(op,X,'-' if sg>0 else '+')
        out.append(s[i:st]+r); i=k+1
    return (''.join(out)+s[i:],n)
def _inc(s,h):
    if h in s: return s
    m=re.match(r'((?://.*\n|\s*\n)*)',s); return s[:m.end()]+h+'\n'+s[m.end():]
def atomics(s):
    if not re.search(r'_Interlocked(ExchangeAdd|Increment|Decrement)|fetch_(add|sub)',s): return
    for ty in ('int','long'):
        for inc in ('post','pre'):
            for dec in ('post','pre'):
                t,n=_atomrep(s,inc,dec,ty)
                if n and t!=s: yield 'at:%s:%s:%s'%(ty,inc,dec),_inc(t,'#include <atomic>')
    _,n=_atomrep(s,'post','post','int')
    if n>1:
        for w in range(min(n,6)):
            t,_=_atomrep(s,'post','post','int',w); yield 'at1:%d'%w,_inc(t,'#include <atomic>')

def atcomb(s):
    # every site of its own: the intrinsic, the operator by value or the operator before
    import itertools
    _,n=_atomrep(s,'post','post','int')
    if not n or n>6: return
    for c in itertools.product(range(4 if n<=4 else 3),repeat=n):
        t=s; ok=True
        for w in range(n-1,-1,-1):
            if c[w]==0: continue
            m={1:('post','post'),2:('pre','pre')}.get(c[w])
            if m: t,_=_atomrep(t,m[0],m[1],'int',w)
            else:
                t2,_=_atomrep(t,'post','post','int',w); t=re.sub(r'\(\*\(std::atomic<int>\*\)(\((?:[^()]|\([^()]*\))*\))\)(\+\+|--)',lambda m:'((std::atomic<int>*)%s)->fetch_%s(1)'%(m.group(1),'add' if m.group(2)=='++' else 'sub'),t2,count=0) if t2!=t else t
        if t!=s: yield 'ac:'+''.join(map(str,c)),_inc(t,'#include <atomic>')

def atmix(s):
    # every locked count of its own: by value (leaves a dead stack slot) or fetch_add/fetch_sub (none)
    import itertools
    _,n=_atomrep(s,'post','post','int')
    if not n or n>8: return
    rx=re.compile(r'\(\*\(std::atomic<int>\*\)(\((?:[^()]|\([^()]*\))*\))\)(\+\+|--)')
    for c in itertools.product('pf',repeat=n):
        t=s
        for w in range(n-1,-1,-1):
            t2,_=_atomrep(t,'post','post','int',w)
            if t2==t: break
            if c[w]=='f':
                i=next((k for k in range(min(len(t),len(t2))) if t[k]!=t2[k]),0)
                m=rx.search(t2,max(0,i-30))
                if m: t2=t2[:m.start()]+'((std::atomic<int>*)%s)->fetch_%s(1)'%(m.group(1),'add' if m.group(2)=='++' else 'sub')+t2[m.end():]
            t=t2
        if t!=s: yield 'am:'+''.join(c),_inc(t,'#include <atomic>')

def ctorparam(s):
    # a constructor `X(T* p) : m(p) { use(m); }` uses the parameter instead of the member, or the other way round
    rx=re.compile(r'(\b\w+\s*\((?:[^()]|\([^()]*\))*\)\s*(?:noexcept\s*)?:\s*(?:[^{};]*?))\{([^{}]*(?:\{[^{}]*\}[^{}]*)*)\}')
    out=[]
    for m in rx.finditer(s):
        inits=re.findall(r'(\w+)\((\w+)\)',m.group(1).split(':',1)[1] if ':' in m.group(1) else '')
        for mem,par in inits:
            if par in ('nullptr','0','true','false') or not par[0].isalpha(): continue
            for a,b in ((mem,par),(par,mem)):
                body=re.sub(r'(?<![\w.>])%s\b'%a,b,m.group(2))
                if body!=m.group(2): out.append((m.start(2),m.end(2),body,a+'>'+b))
    for x,y,t,n in out: yield 'cp:%d:%s'%(x,n),s[:x]+t+s[y:]
    if len(out)>1:
        for d in (0,1):
            t=s; last=len(s)
            for x,y,b,n in reversed(out[d::1] if d==0 else out[1::2]):
                if y<=last: t=t[:x]+b+t[y:]; last=x
            yield 'cpall%d'%d,t

def caslock(s):
    # the count a weak reference takes: loop shapes with compare_exchange, times by-value / fetch forms of the other counts
    rx=re.compile(r'(?:const )?(?:long|int) (\w+) = ([^;]+);\s*while \((?:\1|\1 != 0)\)\s*\{\s*(?:const )?(?:long|int) (\w+) = _InterlockedCompareExchange\(([^,]+), \1 \+ 1, \1\);\s*if \((?:\3 == \1|\1 == \3)\)\s*return true;\s*\1 = \3;\s*\}\s*return false;')
    rx2=re.compile(r'(?:long|int) (\w+);\s*do\s*\{\s*\1 = ([^;]+);\s*if \((?:\1 == 0|!\1)\)\s*return false;\s*\} while \(_InterlockedCompareExchange\(([^,]+), \1 \+ 1, \1\) != \1\);\s*return true;')
    X=lambda p:'(*(std::atomic<int>*)(%s))'%re.sub(r'^\((?:volatile )?long(?: volatile)?\s*\*\)','',p.strip())
    F=[lambda n,i,p:'int %s = %s; while (%s != 0) { if (%s.compare_exchange_strong(%s, %s + 1)) return true; } return false;'%(n,X(p),n,X(p),n,n),
       lambda n,i,p:'int %s = %s; do { if (%s == 0) return false; } while (!%s.compare_exchange_strong(%s, %s + 1)); return true;'%(n,X(p),n,X(p),n,n),
       lambda n,i,p:'int %s; do { %s = %s; if (%s == 0) return false; } while (_InterlockedCompareExchange((long*)%s, %s + 1, %s) != %s); return true;'%(n,n,X(p),n,p,n,n,n)]
    if not rx.search(s) and not rx2.search(s):
        return
    base=[('k',s)]
    for i,f in enumerate(F):
        t=rx.sub(lambda m:f(m.group(1),m.group(2),m.group(4)),s); t=rx2.sub(lambda m:f(m.group(1),m.group(2),m.group(3)),t)
        base.append(('c%d'%i,t))
    for tag,t in base:
        if t!=s: yield 'cas:'+tag,_inc(t,'#include <atomic>')
        try: L=list(atmix(t))
        except Exception: L=[]
        if len(L)>40: L=L[:8]+L[-8:]
        for g,u in L: yield 'cas:%s:%s'%(tag,g),_inc(u,'#include <atomic>')

def swaphelp(s):
    rx=re.compile(r'(?:const )?[\w:<>\* ]+?\b(\w+) = ([^;]+);\s*\n\s*\2 = ([^;]+);\s*\n\s*\3 = \1;')
    M=list(rx.finditer(s))
    if not M: return
    H='template <class SwT> inline void SwapT(SwT& a, SwT& b) { SwT t = static_cast<SwT&&>(a); a = static_cast<SwT&&>(b); b = static_cast<SwT&&>(t); }\n'
    m0=re.match(r'((?://.*\n|\s*\n|#.*\n)*)',s)
    for o in (0,1):
        t=rx.sub(lambda m:'SwapT(%s, %s);'%((m.group(2),m.group(3)) if o==0 else (m.group(3),m.group(2))),s)
        yield 'sw:%d'%o,t[:m0.end()]+H+t[m0.end():]

_sb=re.compile(r'^(?:struct|class|union)\s+(?:__declspec\(\w+\)\s*)?(\w+)[^;{}\n]*\n?\{(.*?)^\};',re.M|re.S)
_fl=re.compile(r'^    ((?:const )?[A-Za-z_][\w:<>, ]*?[\*]*)\s*\b([A-Za-z_]\w*);([^\n]*)\n',re.M)
_q=('unsigned long long','long long','size_t','unsigned __int64','__int64','int64_t','uint64_t')
def nest(s):
    # two neighbouring fields (pointer and pointer, or pointer and count) as one nested struct read through methods
    for m in _sb.finditer(s):
        body=m.group(2); f=[x for x in _fl.finditer(body)]
        for a,b in zip(f,f[1:]):
            if a.end()!=b.start(): continue
            ta,na,tb,nb=a.group(1).strip(),a.group(2),b.group(1).strip(),b.group(2)
            if not ta.endswith('*') or not(tb.endswith('*') or tb in _q): continue
            if len(re.findall(r'^    [\w:<>\* ]+\b%s;'%na,s,re.M))!=1 or len(re.findall(r'^    [\w:<>\* ]+\b%s;'%nb,s,re.M))!=1: continue
            u=len(re.findall(r'(?:->|\.)%s\b'%na,s))+len(re.findall(r'(?:->|\.)%s\b'%nb,s))
            if u<2: continue
            N='Pair_%s_%s'%(na,nb)
            decl='struct %s\n{\n    %s %s;\n    %s %s;\n    %s G%s() const { return %s; }\n    %s G%s() const { return %s; }\n    unsigned long long Size() const { return %s; }\n};\n'%(N,ta,na,tb,nb,ta,na,na,tb,nb,nb,('(unsigned long long)(%s - %s)'%(nb,na)) if tb.endswith('*') and tb==ta and not ta.startswith('void') and 'void' not in ta else '0')
            bo=m.start(2)
            t=s[:m.start()]+'\x01'+s[m.start():bo+a.start()]+'    %s tP_%s;\n'%(N,na)+s[bo+b.end():]
            for n in (na,nb):
                t=re.sub(r'(->|\.)%s\b(?!\s*(?:=(?!=)|\+\+|--|[-+|&]=))'%n,r'\1tP_%s.G%s()'%(na,n),t)
                t=re.sub(r'(->|\.)%s\b(?=\s*(?:=(?!=)|\+\+|--|[-+|&]=))'%n,r'\1tP_%s.%s'%(na,n),t)
                t=re.sub(r'(?:&)((?:\w+(?:->|\.))+)tP_%s\.G%s\(\)'%(na,n),r'&\1tP_%s.%s'%(na,n),t)
                t=re.sub(r'(\+\+|--)((?:\w+(?:->|\.))+)tP_%s\.G%s\(\)'%(na,n),r'\1\2tP_%s.%s'%(na,n),t)
            # uses inside the struct's own methods
            yield 'nest:%s:%s'%(na,nb), t.replace('\x01',decl)
            if tb==ta:
                t2=re.sub(r'\(?((?:\w+(?:->|\.))+)tP_%s\.G%s\(\) - \1tP_%s\.G%s\(\)\)?'%(na,nb,na,na),r'(\1tP_%s.Size())'%na,t)
                if t2!=t: yield 'nestS:%s:%s'%(na,nb), t2.replace('\x01',decl)
def makeret(s):
    # `T x;` with a default constructor becomes `T x = Make_T();`
    for m in _sb.finditer(s):
        n,body=m.group(1),m.group(2)
        if not re.search(r'\b%s\(\)\s*(?::|\{|noexcept|=)'%n,body): continue
        mk='inline %s Make_%s() { %s t; return t; }\n'%(n,n,n)
        for u in re.finditer(r'^(\s+)%s (\w+);'%n,s[m.end():],re.M):
            i=m.end()+u.start()
            yield 'mk:%s:%s'%(n,u.group(2)), s[:m.end()]+'\n'+mk+s[m.end():i]+'%s%s %s = Make_%s();'%(u.group(1),n,u.group(2),n)+s[m.end()+u.end():]
            yield 'mt:%s:%s'%(n,u.group(2)), s[:i]+'%s%s %s = %s();'%(u.group(1),n,u.group(2),n)+s[m.end()+u.end():]
def nullpair(s):
    # default construction through a two-argument constructor given two nulls
    for m in _sb.finditer(s):
        n,body=m.group(1),m.group(2)
        d=re.search(r'\b%s\(\)\s*:\s*(\w+)\((?:nullptr|0)\),\s*(\w+)\((?:nullptr|0)\)\s*\{\s*\}'%n,body)
        if not d: continue
        c=re.search(r'\b%s\(([^,()]+),\s*([^,()]+)\)'%n,body)
        if c:
            yield 'np:'+n, s[:m.start(2)+d.start()]+'%s() : %s(nullptr, nullptr) {}'%(n,n)+s[m.start(2)+d.end():]
        for u in re.finditer(r'^(\s+)%s (\w+);'%n,s[m.end():],re.M):
            i=m.end()+u.start()
            if c: yield 'npm:%s:%s'%(n,u.group(2)), s[:i]+'%s%s %s{ nullptr, nullptr };'%(u.group(1),n,u.group(2))+s[m.end()+u.end():]
def condnew(s):
    for m in re.finditer(r'!\s*(\w+)\s*\?\s*nullptr\s*:\s*(new \(\1\)[^;]*);',s): yield 'cn:%d'%m.start(), s[:m.start()]+'%s ? %s : nullptr;'%(m.group(1),m.group(2))+s[m.end():]
    for m in re.finditer(r'(?<![!\w])(\w+)\s*\?\s*(new \(\1\)[^;:]*):\s*nullptr;',s): yield 'cn:%d'%m.start(), s[:m.start()]+'!%s ? nullptr : %s;'%(m.group(1),m.group(2))+s[m.end():]

# hand-written pointer loops as range-for over a small span or over the container itself (won 0x1405913D0)
SPAN='''template <class T> struct Span_L42
{
    T* pBegin;
    T* pLast;
    T* begin() const { return pBegin; }
    T* end() const { return pLast; }
};
template <class T, class N> struct Vec_L42
{
    T* pBegin;
    N nCount;
    T* begin() { return pBegin; }
    T* end() { return pBegin + nCount; }
};
'''
def _insert_top(s,txt):
    m=None
    for m in re.finditer(r'^(?:#(?:include|pragma)[^\n]*|// iblis:[^\n]*)\n',s,re.M): 
        if m.start()>1500: break
    k=m.end() if m and m.start()<1500 else 0
    # after the last include near the top
    inc=[x.end() for x in re.finditer(r'^#include[^\n]*\n',s,re.M)]
    if inc: k=max(inc)
    return s[:k]+txt+s[k:]
def rangefor(s):
    L=[]
    p1=re.compile(r'for \(((?:const )?[\w:<>]+) ?\* ?(?:const )?(\w+) = ([^;]*?), \* ?(?:const )?(\w+) = ([^;]*); *(?:\2 != \4|\2 < \4|\4 != \2); *(?:\+\+\2|\2\+\+)\)')
    p2=re.compile(r'for \(((?:const )?[\w:<>]+) ?\* ?(\w+) = ([^;,]*); *\2 (?:!=|<) (\w+|[^;]*?\+[^;]*?); *(?:\+\+\2|\2\+\+)\)')
    for rx,two in((p1,1),(p2,0)):
        for m in rx.finditer(s):
            T,p,A=m[1],m[2],m[3].strip(); B=(m[5] if two else m[4]).strip()
            L.append((m,T,p,A,B,two))
    for q,(m,T,p,A,B,two) in enumerate(L):
        i=m.end()
        j=i
        while j<len(s) and s[j] in ' \t\n': j+=1
        if j>=len(s): continue
        e=_stmt_end(s,j)
        if not e or e<=j: continue
        body=s[j:e]
        if body.lstrip().startswith('{'):
            k=body.index('{')+1; new='{ %s* const %s = &tEl_L42; %s'%(T,p,body[k:])
            newv='{ %s* %s = &tEl_L42; %s'%(T,p,body[k:])
        else: new='{ %s* const %s = &tEl_L42; %s }'%(T,p,body); newv=None
        forms=[('val','Span_L42<%s>{ %s, %s }'%(T,A,B))]
        n=None
        x=re.match(re.escape(A)+r' ?\+ ?(.*)$',B) if A else None
        if x: n=x[1].strip()
        if re.match(r'^[\w>.\-\[\]()]*(?:->|\.)?\w+$',A) and not A.endswith(')') and n:
            forms.append(('mem','(Vec_L42<%s, unsigned long long>&)%s'%(T,A)))
            forms.append(('memi','(Vec_L42<%s, int>&)%s'%(T,A)))
        for tag,rng in forms:
            for bt,b in(('c',new),('v',newv)):
                if not b: continue
                # the name of the element must not be used after the loop
                t=s[:m.start()]+'for (%s& tEl_L42 : %s)\n        %s'%(T,rng,b)+s[e:]
                yield 'rf:%d:%s:%s'%(q,tag,bt), _insert_top(t,SPAN)

# tests against zero on an unsigned value as <= 0 and > 0: the value then stays in a register (won 0x140ABF1F0)
def uzero(s):
    ty=['unsigned int','unsigned long long','unsigned short','unsigned char']
    L=[]
    for m in re.finditer(r'(\(|&& |\|\| |return |= |\? |: )(!?)((?:\*?\w+(?:->|\.|\[[^\[\]]*\]))*\w+(?:\(\))?) *(== 0|!= 0|== nullptr|)(?=\)| &&| \|\||;| \?)',s):
        pre,neg,e,op=m[1],m[2],m[3],m[4]
        if re.match(r'^(\d|true|false|nullptr|this$|void$|int$|unsigned|long|char|const)',e) or 'nullptr' in op: continue
        if not neg and not op and pre.strip() not in('(','&&','||'): continue
        if not op and not neg:
            # `if (x)` and conditions only
            k=s.rfind('\n',0,m.start())+1
            if not re.search(r'\b(?:if|while)\b|&&|\|\|',s[k:m.start()+3]): continue
        z=(op=='== 0')!=bool(neg) if op else bool(neg)
        L.append((m.start(),m.end(),pre,e,z))
    for n,(a,b,pre,e,z) in enumerate(L[:60]):
        fld=re.findall(r'\w+',e)[-1]
        t=s[:a]+pre+e+(' <= 0' if z else ' > 0')+s[b:]
        yield 'uz:%d:%s'%(s.count('\n',0,a)+1,fld), t
        for T in ('unsigned int','unsigned long long'):
            u=re.sub(r'(?m)^(\s+)(?:volatile )?(?:int|long|unsigned int|long long|unsigned long)( %s;)'%re.escape(fld),lambda m:m[1]+T+m[2] if T=='unsigned int' else m[0],t)
            if u!=t: yield 'uzu:%d:%s'%(s.count('\n',0,a)+1,fld), u
        t=s[:a]+pre+'(unsigned int)'+e+(' <= 0' if z else ' > 0')+s[b:]
        yield 'uzc:%d:%s'%(s.count('\n',0,a)+1,fld), t
        t=s[:a]+pre+'(unsigned long long)'+e+(' <= 0' if z else ' > 0')+s[b:]
        yield 'uzq:%d:%s'%(s.count('\n',0,a)+1,fld), t

# the current allocator's pointer local to the unit: the link knew that no pointer reaches it (won 0x1412FF610)
def allocst(s):
    if '"D2R/Allocator.h"' in s and 'static IAllocator* g_pAllocator' not in s:
        yield 'as:hdr', re.sub(r'(?m)^#include "D2R/Allocator\.h"','struct IAllocator;\nstatic IAllocator* g_pAllocator;   // 0x0000000141E3F510\n#include "D2R/Allocator.h"',s,count=1)
    m=re.search(r'(?m)^extern (IAllocator\w*\* g_\w+;)([^\n]*141E3F510)',s)
    if m: yield 'as:ext', s[:m.start()]+'static '+m[1]+m[2]+s[m.end():]

# callees declared __declspec(noalias): link-time code generation knew that they keep no pointer (won 0x1412A5CF0)
_DECL=re.compile(r'(?m)^([ \t]*)(static |extern "C" )?((?!virtual|return|typedef|using|friend|new |delete |else|inline|__forceinline|extern|struct|class|template|#|//|static|__declspec)[\w:<>,\*& ]*?[\w\*&>] ?\*?&?)((?:\w+::)?\w+)\(([^;{}]*)\)( const)?;([^\n]*0x[0-9A-Fa-f]{8,}[^\n]*)?$')
def _nadecls(s):
    L=[]
    for m in _DECL.finditer(s):
        if 'noalias' in m[0] or '::' in m[4]: continue
        if not m[7] and not re.match(r'(sub|j)_[0-9A-Fa-f]{8,}',m[4]): continue
        L.append(m)
    return L
def noali(s):
    L=_nadecls(s); I='__declspec(noalias) '
    def put(ms):
        t=s
        for m in reversed(ms): t=t[:m.start(3)]+I+t[m.start(3):]
        return t
    for m in L[:14]: yield 'na:'+m[4], put([m])
    if len(L)>1: yield 'na:all', put(L)
    if 2<len(L)<=8:
        for i in range(len(L)): yield 'na:-'+L[i][4], put(L[:i]+L[i+1:])
def ltcg(s):
    L=_nadecls(s)
    a=s
    for m in reversed(L): a=a[:m.start(3)]+'__declspec(noalias) '+a[m.start(3):]
    def st(t):
        return re.sub(r'(?m)^extern (?!"C")(?!const char)((?:const )?[\w:]+[ \*&]+g_\w+(?:\[\w*\])*;)',lambda m:'static '+m[1] if '[]' not in m[1] else m[0],t)
    for x in list(allocst(a))[:1]: a=x[1]
    b=st(a)
    if a!=s: yield 'lt:na', a
    if b!=a: yield 'lt:nast', b
    c=st(s)
    if c!=s: yield 'lt:st', c
def _splitargs(t):
    out=[];d=0;cur=''
    for ch in t:
        if ch in '(<[{': d+=1
        if ch in ')>]}': d-=1
        if ch==',' and d==0: out.append(cur); cur=''
        else: cur+=ch
    out.append(cur); return out
def iterp(s):
    """a pointer parameter of the target passed as a one-member struct by value (an iterator or handle): 0x140C4C880"""
    ms=list(re.finditer(r'^//[ \t]*0x0*1[0-9A-Fa-f]{8}[^\n]*\n(?P<sig>[^\n;{]*?\b(?P<fn>[A-Za-z_][\w:]*)\((?P<par>[^;{]*?)\))\s*(?:const\s*)?(?:noexcept\s*)?(?::[^{]*)?\{',s,re.M))
    if not ms: return
    m=ms[-1]; par=_splitargs(m.group('par')); short=m.group('fn').split('::')[-1]
    decls=[d for d in re.finditer(r'\b'+re.escape(short)+r'\((?P<par>[^;{}]*?)\)\s*(?:const\s*)?(?:noexcept\s*)?;',s) if d.start()<m.start() and len(_splitargs(d.group('par')))==len(par)]
    def one(idx,cst):
        t=s; ins=''
        p2=list(par)
        for i in idx:
            q=re.match(r'\s*(?P<ty>.*\*)\s*(?P<c>const\s+)?(?P<n>\w+)\s*$',par[i])
            p2[i]=' PtrArg<%s> tArg%d'%(re.sub(r'\*$','',q.group('ty')).strip(),i)
            ins+='\n    %s%s%s = tArg%d.p;'%(q.group('ty'),' const ' if cst else ' ',q.group('n'),i)
        a,b=m.span('par'); body=m.end()
        t=s[:a]+','.join(p2).strip()+s[b:body]+ins+s[body:]
        for d in reversed(decls):
            dp=_splitargs(d.group('par'))
            for i in idx: dp[i]=p2[i]
            t=t[:d.start('par')]+','.join(dp).strip()+t[d.end('par'):]
        h='template <class T> struct PtrArg { T* p; };\n'
        k=0
        for l in re.finditer(r'^(//[^\n]*|#[^\n]*|)\n',t,re.M):
            if l.start()!=k: break
            k=l.end()
        return t[:k]+h+t[k:]
    c=[i for i,p in enumerate(par) if re.match(r'\s*[\w:<>, ]*?[\w>]\s*(\*\s*)+(const\s+)?\w+\s*$',p) and '(' not in p]
    for i in c:
        yield 'itp:%d'%i,one([i],True)
        yield 'itpv:%d'%i,one([i],False)
    if len(c)>1: yield 'itp:all',one(c,True)
