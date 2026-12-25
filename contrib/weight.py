#!/usr/bin/env python3
"""weight.py VA src.cpp [max]: adds an empty loop behind (int)(long long)x for every whole-number or pointer local x at every
statement of the function: it leaves no code but makes x weigh more in the register choice. Prints the best; greedy second round."""
import os,re,sys,subprocess,random,shutil
va,src=sys.argv[1],os.path.abspath(sys.argv[2]); os.chdir(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); MAX=int(sys.argv[3]) if len(sys.argv)>3 else 480
import tempfile; TMP=tempfile.gettempdir()
s0=open(src,errors='replace').read()
def prep(s):
    s=re.sub(r'\{\{(?:\w+:)?([^{}]*?)\|\|.*?\}\}',r'\1',s,flags=re.S) if re.search(r'\{\{(?:\w+:)?[^{}]*\|\|',s) else s
    s=s.replace('||',' or ')
    for _ in range(3): s=s.replace('{{','{ {').replace('}}','} }')
    if '#include <iso646.h>' not in s:
        k=re.match(r'(?:\s*//.*\n)*',s).end(); s=s[:k]+'#include <iso646.h>\n'+s[k:]
    return s
s0=prep(s0)
DECL=re.compile(r'(?:^|[({;])\s*(?:for \()?(?P<t>(?:static |register )?(?:const\s+)?(?:unsigned\s+(?:int|char|short|long long|long)|unsigned|signed char|int|bool|char|short|long long|long|size_t|u?int\d+_t|[A-Za-z_][\w:]*(?:<[^;=<>]*>)?\s*(?:const\s*)?\*+)(?:\s*(?:\*|const\b))*)\s*(?P<n>[A-Za-z_]\w*)\s*(?==[^=]|;|\))')
def variants(s):
    m=re.search(r'^// 0x0*%s\b.*\n'%va,s,re.M|re.I)
    if not m: return []
    b=s.index('\n{',m.end())+2; d=0; e=len(s)
    for k in range(b-1,len(s)):
        if s[k]=='{': d+=1
        elif s[k]=='}':
            d-=1
            if d==0: e=k; break
    sig=s[m.end():b]
    pars=[]
    q=sig[sig.index('('):]
    for p in re.split(r',',q.strip('() \n{')):
        p=re.sub(r'=.*','',p).strip().rstrip(')')
        z=re.match(r'(.*?)([A-Za-z_]\w*)$',p,re.S)
        if z and ('*' in z[1] or re.match(r'(const )?(unsigned|int|bool|char|short|long|signed)\b',z[1].strip())) and '&' not in z[1]: pars.append(z[2])
    # walk lines keeping scopes
    out=[]; scopes=[list(pars)]; pos=b; 
    if s[b]=='\n': pos=b+1
    par=0
    out_pos=[]
    lines=s[pos:e].split('\n'); off=pos; prevctl=False; sw=[]
    for ln in lines:
        st=ln.strip(); start=off; off+=len(ln)+1
        code=re.sub(r'//.*','',ln)
        # can insert before this line?
        ok=par==0 and not prevctl and st and not st.startswith(('{','}','else','case','default','.','+','-','?',':','&','|',')','#','//','while (')) 
        if ok:
            for v in dict.fromkeys(v for sc in scopes for v in sc): out_pos.append((start,v))
        for mm in DECL.finditer(code):
            if mm['t'].split()[0] in('return','delete','else','goto','case','new','struct'): continue
            tgt=scopes[-1]
            if re.match(r'\s*(for|if|while)\b',code) and '{' not in code: pend=mm['n']; scopes.append([pend]); scopes.pop(); scopes[-1].append(pend) if False else None
            else: tgt.append(mm['n'])
        c=code.count('{')-code.count('}')
        for ch in code:
            if ch=='{': scopes.append([])
            elif ch=='}' and len(scopes)>1: scopes.pop()
        par+=code.count('(')-code.count(')')
        c2=code.strip()
        prevctl=bool(c2) and not c2.endswith((';','{','}',':')) or (prevctl and not c2)
        if c2.endswith(':') : prevctl=False
    return [s[:p]+'if ((int)(long long)%s) { for (int nOnce = 1; nOnce < 2; ++nOnce) { } }\n'%v+s[p:] for p,v in out_pos]
def run(L):
    open(os.path.join(TMP,'wt_%s.cpp'%va),'w').write('{{z:'+'||'.join(L)+'\n}}\n')
    o=subprocess.run(['python3','contrib/vary.py',va,os.path.join(TMP,'wt_%s.cpp'%va),'2000'],capture_output=True,text=True).stdout.strip().split('\n')
    best=[l for l in o if l.startswith('(')][:1]
    base=re.findall(r'choice 0: 0=(\w+)',o[-1])
    return (eval(best[0]) if best else None),(base[0] if base else '?')
V=variants(s0); random.seed(1)
n=len(V)
if n>MAX: V=random.sample(V,MAX)
if not V: print(va,'no places'); sys.exit()
b,base=run([s0]+V)
line=f'{va} places {n} base {base} best {b[0] if b else None}'
if b and base.isdigit() and b[0]<int(base):
    best=open(os.path.join(TMP,'iblis_vary',va+'.best.cpp')).read(); shutil.copy(os.path.join(TMP,'iblis_vary',va+'.best.cpp'),os.path.join(TMP,'wt_%s.best.cpp'%va))
    if b[0]>0:
        V=variants(best)
        if len(V)>MAX: V=random.sample(V,MAX)
        c,_=run([best]+V)
        if c and c[0]<b[0]: shutil.copy(os.path.join(TMP,'iblis_vary',va+'.best.cpp'),os.path.join(TMP,'wt_%s.best.cpp'%va)); line+=' second %d'%c[0]
print(line)
