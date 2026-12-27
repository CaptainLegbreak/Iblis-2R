"""flat.py: write the calls of functions with dropped arguments out in place of their Call_ wrapper"""
import re,sys
sys.path.insert(0,'/home/claude/iblis-2r/tools')
W=re.compile(r'^static __forceinline ([^\n(]*?)\b(Call_\w+)\(([^\n]*?)\) \{ (?:return )?(?:\(([^()\n]*)\))?(\w+)\((.*)\); \}[ \t]*$',re.M)
def split(s):
    o=[];d=0;c=''
    q=None
    for i,ch in enumerate(s):
        if q:
            c+=ch
            if ch==q and s[i-1]!='\\': q=None
            continue
        if ch in '"\'': q=ch
        if ch in '([{': d+=1
        if ch in ')]}': d-=1
        if ch==',' and d==0: o.append(c.strip()); c=''
        else: c+=ch
    if c.strip(): o.append(c.strip())
    return o
def close(t,i):
    d=0;q=None
    for k in range(i,len(t)):
        ch=t[k]
        if q:
            if ch==q and t[k-1]!='\\': q=None
            continue
        if ch in '"\'': q=ch
        elif ch=='(': d+=1
        elif ch==')':
            d-=1
            if not d: return k
def flat(t,only=None):
    for m in list(W.finditer(t)):
        R,n,ps,cr,callee,cas=m.groups()
        if only is not None:
            a=re.findall(r'([0-9A-F]{9})\b',callee); 
            if not (a and int(a[-1],16) in only) and callee not in only: continue
        ps=split(ps); cas=split(cas); nm=[re.search(r'(\w+)$',p)[1] for p in ps]
        b=t.rfind('\nnamespace ',0,m.start()); e=t.find('\n}\n',m.end()) if b>=0 and '\n}\n' not in t[b:m.start()] else len(t)
        s=t[m.end():e]; i=0
        while 1:
            k=re.compile(r'(?<![\w:])'+n+r'\(').search(s,i)
            if not k: break
            j=close(s,k.end()-1)
            if j is None: break
            ar=split(s[k.end():j])
            if len(ar)!=len(nm): i=k.end(); continue
            d=dict(zip(nm,ar)); out=[]
            for c in cas:
                def f(z):
                    a=d[z[0]]; lone=re.fullmatch(r'[\w.>-]+(\([^()]*\))?|-?\d+|".*"',a)
                    return a if lone or c==z[0] else '('+a+')'
                x=re.sub(r'\b('+'|'.join(nm)+r')\b',f,c) if nm else c
                x=re.sub(r'^\((?:int|unsigned int|bool|unsigned char)\)(0|\d+)$',r'\1',x); out.append(x)
            x=('('+cr+')' if cr and cr.strip()!='void' else '')+callee+'('+', '.join(out)+')'
            s=s[:k.start()]+x+s[j+1:]; i=k.start()+len(x)-sum(map(len,out))
        t=t[:m.end()]+s+t[e:]
    return t
def rev():
    import os; c=os.getcwd(); os.chdir('/home/claude/iblis-2r')
    try:
        import ltcg; return ltcg.reviewed()
    finally: os.chdir(c)
_R=None
def table():
    global _R
    if _R is None: _R=rev()
    return _R
def voidp(p):
    p=re.sub(r'\b(struct|class|enum)\s+','',p.strip())
    return ('const void*' if 'const' in p else 'void*') if '*' in p and not re.fullmatch(r'(const )?(char|int|unsigned int|unsigned char|void|short|unsigned short|long long|unsigned long long|float|double|bool)( const)? ?\*',p) else p
DEC=r'^[ \t]*(?!static|return|typedef|using)([\w:][\w:<> ]*?[ *&]+)(%s)\(([^\n()]*)\);[ \t]*(//[^\n]*)$'
def hoist(t):
    """callees that lose arguments on the stack are declared outside every namespace: match.py can only count their arguments there"""
    R=table(); L=[]
    for m in re.finditer(DEC%r'\w+',t,re.M):
        a=re.search(r'0x([0-9A-Fa-f]+)',m[4] or '')
        if not a: continue
        d=R.get(int(a[1],16)) or ()
        if not any(p>=4 for p in d): continue
        b=t.rfind('\nnamespace ',0,m.start())
        if t.startswith('namespace ') and b<0: b=0
        if b>=0 and '\n}\n' not in t[b:m.start()]: L.append((m[2],int(a[1],16)))
    if not L: return t
    t=flat(t,{a for _,a in L}); top=[]
    for n,a in dict.fromkeys(L):
        D=list(re.finditer(DEC%n,t,re.M)); 
        if not D: continue
        m=D[0]; rt=m[1].strip(); ps=[voidp(p) for p in split(m[3])]
        if '&' in m[3] or re.search(r'\b(?!unsigned|int|char|bool|void|long|short|float|double|const)\w+\b(?!.*\*)',rt): continue
        r2=voidp(rt); 
        # what is passed by value must be a plain type
        if any('*' not in p and not re.fullmatch(r'(unsigned |const |long |short )*(int|char|bool|long|short|float|double)',p) for p in ps): continue
        top.append('%s %s(%s);   // 0x%016X'%(r2,n,', '.join(ps),a))
        for z in reversed(D):
            q=z.start(); l=t.rfind('\n',0,q-1)+1
            if t[l:q].startswith('// iblis: differs'): q=l
            t=t[:q]+t[z.end()+1:]
        def f(z): return ('('+rt+')' if r2!=rt else '')+'::'+n+'('
        t=re.sub(r'(?<![\w:.>])(?:\w+::)?'+n+r'\((?=[^\n]*[;)])',f,t)
    if not top: return t
    i=0
    for m in re.finditer(r'^#include[^\n]*\n',t,re.M): i=m.end()
    return t[:i]+'\n'.join(top)+'\n'+t[i:]
if __name__=='__main__':
    print(hoist(open(sys.argv[1]).read()))
