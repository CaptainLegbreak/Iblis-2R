# ipclean.py VA CALLEE src : ok.cpp = source with the callee's solved definition put in place of its declaration (static noinline), arguments cast
import sys,re,os
v,a,f=sys.argv[1:4]; R='/home/claude/iblis-2r/'
s=open(R+(f'work/{v}/{f}.cpp' if f!='best' else f'queue/attempted/{v}/best.cpp')).read()
p=[R+f'queue/{d}/{a}/candidate.cpp' for d in('matched','submitted') if os.path.exists(R+f'queue/{d}/{a}/candidate.cpp')][0]
c=open(p).read()
m=[x for x in re.finditer(r'//\s*0x0*([0-9A-Fa-f]{9,})\b[^\n]*\n((?:\s*//[^\n]*\n)*)\s*([^\n;{}]*?\b(\w+)\s*\(([^;{}]*)\)\s*\{)',c) if x[1].upper()==a][-1]
nm=m[4]; sig=m[3]; 
c=c[:m.start(3)]+'static __declspec(noinline) '+c[m.start(3):]
c=c[:m.start()]+f'// {nm}: its solved definition, kept as a call (noinline) so the compiler sees which registers it leaves alone, as the link-time build did.\n'+c[m.start():]
d=re.search(r'^[^\n;{}]*?\b(\w+)\s*\([^;{}]*\)\s*;[^\n]*?//[^\n]*?0x0*%s\b[^\n]*\n(?:// iblis: differs[^\n]*\n)?'%a,s,re.M)
on=d[1]; oret=re.sub(r'\b%s.*'%on,'',d[0],flags=re.S).strip()
# types of the callee's parameters
def split(t):
    o=[];k=0;x=''
    for ch in t:
        if ch in '([{<': k+=1
        if ch in ')]}>': k-=1
        if ch==',' and k==0: o.append(x.strip()); x=''
        else: x+=ch
    if x.strip(): o.append(x.strip())
    return o
ty=[re.sub(r'\s*\b\w+$','',x) if re.search(r'[\*&\s]\w+$',x) and not re.search(r'^(?:unsigned\s+)?(?:int|char|short|long|bool|float)$',x) else x for x in split(m[5])]
t=s[d.end():]; out='';k=0
for u in re.finditer(r'(?<![\w:.>])%s\s*\('%on,t):
    j=u.end(); q=1
    while q: q+=(t[j]=='(')-(t[j]==')'); j+=1
    A=split(t[u.end():j-1]); B=['reinterpret_cast<%s>(%s)'%(T,x) if '*' in T and x!='nullptr' else x for T,x in zip(ty,A)]
    out+=t[k:u.start()]+nm+'('+', '.join(B)+')'; k=j
t=out+t[k:]
inc=lambda z:re.findall(r'^\s*#\s*include[^\n]*\n',z,re.M)
I=list(dict.fromkeys(x.strip()+'\n' for x in inc(s)+inc(c))); strip=lambda z:re.sub(r'^\s*#\s*include[^\n]*\n','',z,flags=re.M)
# drop types both define alike / forward
open(R+f'work/{v}/ok.cpp','w').write(''.join(I)+'\n'+strip(c)+'\n'+strip(s[:d.start()])+strip(t))
