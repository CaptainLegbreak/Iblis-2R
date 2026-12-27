"""Rewrites that carry a debug-build source over to the release build (what the two builds differ in)."""
import re
JS=re.compile(r'(\((?:const char|void|char const|char)\s*\*\)\s*)?L?"D:(?:[^"\\]|\\.)*"(\s*,\s*)((?:\([\w \*]+\)\s*)?\d+|0x[0-9A-Fa-f]+)?(\s*,\s*(?:\([\w \*]+\)\s*)?"(?:[^"\\]|\\.)*")?')
FLD=re.compile(r'^([ \t]+)(unsigned char|bool|char|int|unsigned int|short|unsigned short|float|unsigned long long|long long|void\*)([ \t]+)(\w+)(;[ \t]*//[ \t]*\+?0x[0-9A-Fa-f]+[^\n]*)$',re.M)
ALT={'unsigned char':['bool','char'],'bool':['unsigned char'],'char':['bool','unsigned char'],'int':['unsigned int'],'unsigned int':['int'],'short':['unsigned short'],'unsigned short':['short'],'long long':['unsigned long long'],'unsigned long long':['long long']}
STM=re.compile(r'^([ \t]+)((?!return\b|break\b|case\b|default\b|else\b|goto\b|struct\b|typedef\b|using\b|virtual\b|extern\b|static\b|do\b|\}|\{|#|//)[^\n{}]*;)[ \t]*(//[^\n]*)?$',re.M)
def bodies(t):
    """spans of function bodies (outermost { after a ')' )"""
    out=[]
    for m in re.finditer(r'\)[ \t]*(?:const[ \t]*)?\n?[ \t]*\{',t):
        i=m.end()-1
        if out and i<out[-1][1]: continue
        d=0
        for k in range(i,len(t)):
            if t[k]=='{': d+=1
            elif t[k]=='}':
                d-=1
                if d==0: out.append((i,k+1)); break
    return out
def dm(t,main=0):
    out=[]
    def add(k,x):
        if x!=t: out.append((k,x))
    def js(m,ln=True,nm=True): return (m[1] or '')+'""'+(m[2]+('0' if ln and m[3] else (m[3] or '')))+(re.sub(r'"(?:[^"\\]|\\.)*"$','""',m[4]) if nm and m[4] else (m[4] or ''))
    def lines(f): return '\n'.join(l if ('LogRelease' in l or l.startswith('#') or 'HALT' in l) else JS.sub(f,l) for l in t.split('\n'))
    if '"D:' in t:
        add('files',lines(js)); add('files2',lines(lambda m:js(m,False,False))); add('files3',lines(lambda m:js(m,True,False)))
    n=0
    for m in re.finditer(r'(?:\((?:const char|char const|void|char|const void)\s*\*\)\s*)?L?"(?:[^"\\\n]|\\.)*"(?=\s*[,)])',t):
        l=t[t.rfind('\n',0,m.start())+1:m.start()]
        if l.lstrip().startswith('#') or 'LogRelease' in l or 'BC_' in l or 'ASSERT' in l: continue
        n+=1
        if n>12: break
        add('str0:%d'%n,t[:m.start()]+'nullptr'+t[m.end():]); add('stre:%d'%n,t[:m.start()]+'""'+t[m.end():])
    H=re.compile(r'\(\(void\)\(FOG_DisplayHalt\(6, "", FOG_GetReturnAddress\(\), 0\), exit\(-1\), 0\)\)')
    hs=list(H.finditer(t))
    if hs:
        add('nohalt',H.sub('((void)0)',t))
        if len(hs)>1:
            for i,m in enumerate(hs): add('nohalt%d'%i,t[:m.start()]+'((void)0)'+t[m.end():])
    A=list(re.finditer(r'(?m)^[ \t]*D2_ASSERT\(.*\);$',t))
    if A:
        for i,m in enumerate(A[:40]): add('noas:%d'%i,t[:m.start()]+t[m.end():])
        S=re.findall(r'(?m)^namespace (dbg_\w+)',t)
        for ns in S:
            i=t.find('namespace '+ns); j=t.find('\nnamespace ',i+5); j=len(t) if j<0 else j
            if t.count('D2_ASSERT(',i,j)>1: add('noasf:'+ns,t[:i]+re.sub(r'(?m)^[ \t]*D2_ASSERT\(.*\);$','',t[i:j])+t[j:])
    if 'D2_ASSERT(' in re.sub('BC_ASSERT','',t):
        for i,m in enumerate(list(re.finditer(r'(?m)^([ \t]*)BC_ASSERT\(([^",]*(?:\([^()"]*\))?[^",]*)\);$',t))[:40]): add('as:%d'%i,t[:m.start()]+m[1]+'D2_ASSERT('+m[2]+');'+t[m.end():])
    B=bodies(t); inb=lambda a: any(x<a<y for x,y in B)
    for m in FLD.finditer(t):
        if inb(m.start()): continue
        for a in ALT.get(m[2],()): add('fld:%s:%s'%(m[4],a),t[:m.start()]+m[1]+a+m[3]+m[4]+m[5]+t[m.end():])
    for m in STM.finditer(t):
        if not inb(m.start()): continue
        if re.match(r'(?:const |unsigned |struct )*[\w:<>\*]+[ \*&]+\w+(\[\w*\])*( = \{\})?;$',m[2]): continue
        add('del:'+m[2][:40],t[:m.start()]+t[m.end():])
    # parameters / return types of the inlined ones
    for a,b in B:
        h=t.rfind('\n',0,t.rfind(')',0,a))+1; sig=t[h:a]
        for m in re.finditer(r'\b(unsigned char|bool|unsigned int|int|char|unsigned long long|long long)\b(?! \*|\*)',sig):
            if m[1] in('int','char','long long') and sig[:m.start()].endswith('unsigned '): continue
            for q in ALT[m[1]]:
                x=t[:h+m.start()]+q+t[h+m.end():]; add('sig:%s:%s'%(m[1],q),x)
                # the declaration with it (members, forward declarations)
                fn=re.search(r'(~?\w+)\s*\(',sig); 
                if not fn: continue
                i=sig[fn.end():m.start()].count(',') if m.start()>=fn.end() else -1
                def dec(k):
                    P=k[2].split(',')
                    if i<0: return re.sub(r'(?<!\w)(?<!unsigned )'+m[1]+r'(?!\w)',q,k[1],count=1)+k[2]+k[3]
                    if i<len(P): P[i]=re.sub(r'(?<!\w)(?<!unsigned )'+m[1]+r'(?!\w)',q,P[i],count=1)
                    return k[1]+','.join(P)+k[3]
                y=re.sub(r'^((?!static __forceinline)[^\n(]*(?<![\w:])'+re.escape(fn[1])+r'\()([^()\n]*)(\)(?: const)?;)',dec,x,flags=re.M)
                if y!=x: add('sigd:%s:%s'%(m[1],q),y)
        body=t[a:b]
        for m in re.finditer(r'^[ \t]+(?:const )?(unsigned char|bool|unsigned int|int|char|unsigned long long|long long|short|unsigned short)(?= \w+(?: =[^=]|;))',body,re.M):
            for q in ALT[m[1]]: add('loc:%s:%s'%(body[m.end():m.end()+12].strip(),q),t[:a+m.start(1)]+q+t[a+m.end(1):])
        for m in re.finditer(r'\((int|unsigned int|unsigned long long|long long|unsigned char|bool)\)(?=[\w(*])',body):
            for q in ALT[m[1]][:1]: add('cast:%d'%m.start(),t[:a+m.start(1)]+q+t[a+m.end(1):])
        for m in re.finditer(r'(?<![\w.>)\]])(\(?[\w.>\[\]-]+(?:\([^()]*\))?) ([+*&|^]|==|!=) ([\w.>\[\]-]+(?:\([^()]*\))?\)?)(?![\w.\[(>-])',body):
            x,op,y=m.groups()
            if x.count('(')!=x.count(')') or y.count('(')!=y.count(')'): continue
            add('com:'+m[0][:30],t[:a+m.start()]+f'{y} {op} {x}'+t[a+m.end():])
        for m in re.finditer(r'\(char\*\)\s*([\w.>()-]+?) \+ (\w+)\b',body): add('padd',t[:a+m.start()]+f'{m[2]} + (char*){m[1]}'+t[a+m.end():])
        # local: moved over the next / previous statement
        ls=list(re.finditer(r'^([ \t]+)([^\n{}]*;)[ \t]*$',body,re.M))
        for p,q in zip(ls,ls[1:]):
            if p.end()+1==q.start() and p[1]==q[1] and not re.match(r'\s*(return|break|goto|case|continue)',q[2]) :
                n=re.match(r'.*?(\w+)(?: =[^=]|;)',p[2]); 
                if n and re.match(r'(?:const |unsigned |struct )*[\w:<>\*]+[ \*&]+\w+( =|;)',p[2]) and re.search(r'\b'+n[1]+r'\b',q[2]): continue
                add('swp:'+p[2][:25],t[:a+p.start()]+q[0]+'\n'+p[0]+t[a+q.end():])
        # a statement moved further within its run
        run=[]
        for x in ls+[None]:
            if x and run and run[-1].end()+1==x.start() and run[-1][1]==x[1] and not re.match(r'\s*(return|break|goto|case|continue)',x[2]): run.append(x); continue
            if len(run)>2:
                S=[r[0] for r in run]
                for i in range(len(S)):
                    for j in range(len(S)):
                        if abs(i-j)<2: continue
                        n=re.match(r'(?:const |unsigned |struct )*[\w:<>\*]+[ \*&]+(\w+)(?: =|;|\[)',run[i][2])
                        if n and any(re.search(r'\b'+n[1]+r'\b',q) for q in S[i+1:j+1]): continue
                        Q=S[:i]+S[i+1:]; Q.insert(j,S[i]); add('mv:%d:%d:'%(i,j)+run[i][2][:20],t[:a+run[0].start()]+'\n'.join(Q)+t[a+run[-1].end():])
            run=[x] if x else []
        for m in re.finditer(r'if \(!(\w[\w.>()-]*)\)\n([ \t]*)(\{(?:[^{}]|\{[^{}]*\})*\})\n\2else\n\2(\{(?:[^{}]|\{[^{}]*\})*\})',body):
            add('ifs',t[:a+m.start()]+f'if ({m[1]})\n{m[2]}{m[4]}\n{m[2]}else\n{m[2]}{m[3]}'+t[a+m.end():])
        # a value that the last call gives and a void function drops
        m=re.search(r'^([ \t]+)([\w:]+\([^\n{}]*\));\n\s*\}$',body,re.M)
        if m and re.search(r'\bvoid ',sig) and not re.search(r'\breturn\b',body):
            k=sig.index('void ') if 'void ' in sig else -1
            if k>=0 and k<sig.find('('):
                for q in ('int','void*'):
                    n=re.search(r'(\w+)\s*\(',sig); x=t[:h]+sig.replace('void ',q+' ',1)+body[:m.start()]+m[1]+'return '+('' if q=='int' else '(void*)')+m[2]+';'+body[m.end(2)+1:]+t[b:]
                    add('vret:'+q,re.sub(r'(?m)^([^\n(]*)\bvoid (?=[\w:]*\b'+n[1]+r'\([^\n]*\);)',lambda z:z[1]+q+' ',x) if n else x)
    try:
        import wid
        for n,x in wid.wids(t): add('wid:'+n,x)
    except Exception: pass
    for m in list(re.finditer(r'(?<![\w.>)])((?:\w+(?:->|\.))+\w+)\[(\d+)\] & (0x[0-9A-Fa-f]+|\d+)\b',t))[:16]:
        if inb(m.start()):
            k=int(m[2]); c=int(m[3],0)
            if c<256 and k<8:
                w=k//4*4; add('dw:%d'%m.start(),t[:m.start()]+'*(unsigned int*)%s & 0x%X'%(m[1] if not w else '(%s + %d)'%(m[1],w),c<<8*(k-w))+t[m.end():])
    # a call inside a call's arguments gets a variable first
    import flat
    nt=0
    for m in re.finditer(r'^([ \t]+)(if \(!?|return |[\w:<>\*]+[ \*]+\w+ = |\w[\w.>()-]* = |)(\([^()\n]*\))?([\w:]+)\(([^\n]*)$',t,re.M):
        if not inb(m.start()) or nt>=24: continue
        i=m.start(5)-1; j=flat.close(t,i)
        if j is None or '\n' in t[i:j]: continue
        ar=flat.split(t[i+1:j]); 
        for q,x in enumerate(ar):
            if not re.fullmatch(r'(?:\([^()\n]*\))?[\w:]+\(.*\)',x) or re.match(r'\w+\(\)$',x) and 0: continue
            nt+=1; b=list(ar); b[q]='tmp%d'%nt
            pre=t[:m.start()]; 
            if re.search(r'(\belse|\bif \([^\n]*\)|\))\s*$',pre): 
                add('tmp:%d'%nt,pre+m[1][:-4]+'{\n'+m[1]+'auto tmp%d = %s;\n'%(nt,x)+m[1]+t[m.start(2):i+1]+', '.join(b)+t[j:t.find('\n',j)]+'\n'+m[1][:-4]+'}'+t[t.find('\n',j):]) if m[2][:2]!='if' else None
            else: add('tmp:%d'%nt,pre+m[1]+'auto tmp%d = %s;\n'%(nt,x)+m[1]+t[m.start(2):i+1]+', '.join(b)+t[j:])
    # what a known callee returns: bool or a byte (its own source says one of them at will)
    for m in re.finditer(r'^namespace (Known_(\w+))\n?\s*\{',t,re.M):
        e=t.find('\n}\n',m.end()); K=t[m.start():e]
        f=re.search(r'^(static __declspec\(noinline\) )(bool|unsigned char|char)( [^\n]*)$',K,re.M)
        if not f: continue
        for q in {'bool':['unsigned char'],'unsigned char':['bool'],'char':['bool']}[f[2]]:
            K1=re.sub(r'(__forceinline )(?:%s)( Call\()'%f[2],r'\1'+q+r'\2',K[:f.start(2)]+q+K[f.end(2):])
            K2=re.sub(r'\b%s\b'%f[2],q,K)
            fn=re.search(r'(\w+)\(',f[3])[1]
            def kout(x): return re.sub(r'^static __forceinline [^\n]*\b(?:Ask|Call)_'+fn+r'\([^\n]*$',lambda z:re.sub(r'\b%s\b'%f[2],q,z[0]),x,flags=re.M)
            T=kout(t[e:]); add('kret:'+m[1]+q,t[:m.start()]+K1+T); add('kretall:'+m[1]+q,t[:m.start()]+K2+T)
    # parameter types in the declarations of the functions it calls
    nd=0; IN=''.join(t[x:y] for x,y in B)
    for m in re.finditer(r'^(?!static|\s|//|#)([^\n()=]*?(\w+)\()([^()\n]+)(\);[^\n]*)$',t,re.M):
        if inb(m.start()) or not re.search(r'\b'+m[2]+r'\(',IN): continue
        P=m[3].split(',')
        for i,p in enumerate(P):
            z=re.fullmatch(r'(\s*)(unsigned char|bool|unsigned int|int|char|unsigned long long|long long|short|unsigned short)( \w+)?',p)
            if z and nd<40:
                for q in ALT[z[2]]: nd+=1; add('dec:%s:%d:%s'%(m[2],i,q),t[:m.start(3)]+','.join(P[:i]+[z[1]+q+(z[3] or '')]+P[i+1:])+t[m.end(3):])
    for a,b in (('memcpy','memmove'),('memmove','memcpy')):
        for i,m in enumerate(list(re.finditer(r'\b'+a+r'\(',t))[:12]):
            if inb(m.start()): add(f'mem:{a}{i}',t[:m.start()]+b+t[m.start()+len(a):])
    return out
