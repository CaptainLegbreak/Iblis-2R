"""clean.py va|file... : take out what w4.py reports, one line at a time, keeping EQUAL. fin/<va>.cpp is rewritten"""
import sys,re,os,shutil,subprocess
import w4
R='/home/claude/iblis-2r'
def cmp(p,v):
    r=subprocess.run(['python3','tools/match.py','0x'+v,'--scratch','--src',os.path.abspath(p)],cwd=R,capture_output=True,text=True); return '\nEQUAL' in '\n'+r.stdout+r.stderr
def edit(L,c,n):
    """-> new line list or None"""
    l=L[n-1]; s=l.strip()
    if c=='C4101': return L[:n-1]+L[n:] if s.endswith(';') and '(' not in s else None
    if c=='C4189':
        m=re.match(r'^(\s*)(?:const\s+)?[\w:\s\*&<>]+?\b(\w+)(?:\[[^\]]*\])?\s*=\s*(.*);\s*$',l)
        if not m:
            m2=re.match(r'^(\s*)[\w:\s\*&<>]+?\b(\w+)\s*(?:\(.*\)|\{.*\});\s*$',l); return L[:n-1]+L[n:] if m2 else None
        e=m[3]
        if re.search(r'\w\s*\(|\+\+|--|(?<![=!<>])=(?!=)',re.sub(r'\((?:const |unsigned |signed |struct )*[\w:]+[\s\*&]*\)\s*(?=[\w(*&])|sizeof\([^)]*\)','',e)): return L[:n-1]+[m[1]+re.sub(r'^\((?:[\w: ]+[\s\*&]*)\)(?=[\w:]+\()','',e)+';']+L[n:]
        return L[:n-1]+L[n:]
    if c=='C4702':
        if re.match(r'^(return\b.*|break|[\w>.\-*()\[\] ]+=.*);$',s): return L[:n-1]+L[n:]
        if re.match(r'^return\b.*;$',L[n].strip() if n<len(L) else ''): return L[:n]+L[n+1:]
    return None
def forms(t):
    """readability rewrites that leave the meaning alone, each tried by itself"""
    I=r'(?P<i>[ \t]*)'
    for m in re.finditer(r'^'+I+r'do\n(?P=i)\{\s*\} while \((?:false|0)\);\n',t,re.M): yield t[:m.start()]+t[m.end():]
    for m in re.finditer(r'^'+I+r'do\n(?P=i)\{\n(?P<b>(?:(?!(?P=i)\})[^\n]*\n)*)(?P=i)\} while \((?:false|0)\);\n',t,re.M):
        if not re.search(r'\b(break|continue)\b',m['b']): yield t[:m.start()]+m['b']+t[m.end():]
    for m in re.finditer(r'^'+I+r'if \((?P<c>[^\n]*)\)\n(?P=i)\{\s*\}\n(?P=i)else\n',t,re.M): 
        c=m['c']; k=re.fullmatch(r'([\w>.\-]+) (!=|==) ([\w>.\-]+)',c); c=f"{k[1]} {'==' if k[2]=='!=' else '!='} {k[3]}" if k else '!'+c if re.fullmatch(r'\w+',c) else f'!({c})'
        yield t[:m.start()]+f"{m['i']}if ({c})\n"+t[m.end():]
    for m in re.finditer(r'^'+I+r'if \([^\n]*\)\n(?P=i)\{\s*\}\n(?!\s*else)',t,re.M):
        if not re.search(r'\w\(',m[0].split('(',1)[1]): yield t[:m.start()]+t[m.end():]
    for m in re.finditer(r'^[ \t]*(\w+) = \1;\n',t,re.M): yield t[:m.start()]+t[m.end():]
    for m in re.finditer(r'^'+I+r'if \((?:false|0)\)\n(?P=i)\{\n(?:(?!(?P=i)\})[^\n]*\n)*(?P=i)\}\n(?!\s*else)',t,re.M): yield t[:m.start()]+t[m.end():]
    for m in re.finditer(r'^'+I+r'(?P<a>[^\n]* = 0;)\n(?P=i)(?P=a)\n',t,re.M): yield t[:m.start()]+m['i']+m['a']+'\n'+t[m.end():]
def reform(p,v):
    t=open(p).read(); q=p[:-4]+'_cl.cpp'
    # all at once first
    x=t; n=0
    while n<80:
        for y in forms(x): x=y; n+=1; break
        else: break
    if x==t: return 0
    open(q,'w').write(x)
    if cmp(q,v): open(p,'w').write(x); os.remove(q); return n
    k=0; bad=set(); g=0
    while g<40:
        for y in forms(t):
            if y in bad: continue
            g+=1; open(q,'w').write(y)
            if cmp(q,v): t=y; k+=1; break
            bad.add(y)
            if g>=40: break
        else: break
    open(p,'w').write(t); os.path.exists(q) and os.remove(q); return k
def clean(p,v,say=True):
    reform(p,v)
    for _ in range(12):
        w=w4.check(p)
        if not w: return True
        T=open(p).read(); L=T.split('\n'); ok=False
        for c,n,t,x in sorted(w,key=lambda z:-z[1]):
            N=edit(L,c,n)
            if N is None: continue
            q=p[:-4]+'_cl.cpp'; open(q,'w').write('\n'.join(N))
            e=cmp(q,v); os.remove(q)
            if e: open(p,'w').write('\n'.join(N)); ok=True; break
        if not ok:
            if say: print(v,'left:',w[:4])
            return False
    return False
if __name__=='__main__':
    for v in sys.argv[1:]:
        print(v,clean(f'fin/{v}.cpp',v))
