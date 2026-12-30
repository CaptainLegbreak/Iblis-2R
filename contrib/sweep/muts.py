"""Single rewrites for contrib/sweep: each generator takes a source and yields (tag, rewritten source).

statics   an extern global as a static one: the compiler then knows no pointer reaches it, as the link did
params    the type of one parameter or of the result in a callee's declaration
passthru  the target passes its own next parameters on, unseen: the registers already hold them
bodies    the verified body of a callee kept in the unit (for the score only: write it by hand after a hit)
interl    the forms of `count - 1 == 0` after a locked add
alloc     the usual form of the default allocator's first use
adds      operand order and index types; noexc  noexcept and noreturn on callees (both gave nothing on 2026-12-30)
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
RQ=os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))),'queue','')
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
