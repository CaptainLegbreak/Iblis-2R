"""Rewrites that carry a debug-build source over to the release build (what the two builds differ in)."""
import re
JS=re.compile(r'(\((?:const char|void|char const|char)\s*\*\)\s*)?L?"D:(?:[^"\\]|\\.)*"(\s*,\s*)((?:\([\w \*]+\)\s*)?\d+|0x[0-9A-Fa-f]+)?(\s*,\s*(?:\([\w \*]+\)\s*)?"(?:[^"\\]|\\.)*")?')
FLD=re.compile(r'^([ \t]+)(unsigned char|bool|char|int|unsigned int|short|unsigned short|float|long long|void\*)([ \t]+)(\w+)(;[ \t]*//[ \t]*\+?0x[0-9A-Fa-f]+[^\n]*)$',re.M)
ALT={'unsigned char':['bool','char'],'bool':['unsigned char'],'char':['bool','unsigned char'],'int':['unsigned int'],'unsigned int':['int'],'short':['unsigned short'],'unsigned short':['short']}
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
        for m in re.finditer(r'\b(unsigned char|bool|unsigned int|int|char)\b(?! \*|\*)',sig):
            if m[1]=='int' and sig[:m.start()].endswith('unsigned '): continue
            for q in ALT[m[1]]: add('sig:%s:%s'%(m[1],q),t[:h+m.start()]+q+t[h+m.end():])
        body=t[a:b]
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
        for m in re.finditer(r'if \(!(\w[\w.>()-]*)\)\n([ \t]*)(\{(?:[^{}]|\{[^{}]*\})*\})\n\2else\n\2(\{(?:[^{}]|\{[^{}]*\})*\})',body):
            add('ifs',t[:a+m.start()]+f'if ({m[1]})\n{m[2]}{m[4]}\n{m[2]}else\n{m[2]}{m[3]}'+t[a+m.end():])
    return out
