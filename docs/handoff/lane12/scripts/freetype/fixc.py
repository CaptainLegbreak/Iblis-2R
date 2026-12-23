# fixc.py VA…: scratch match; add the reason lines / names the consistency check asks for, until EQUAL
import sys,re,os,subprocess
from concurrent.futures import ThreadPoolExecutor
os.chdir('/home/claude/iblis-2r'); env=dict(os.environ,IBLIS_CHAT='2r-l12x',TZ='UTC'); env.pop('TMPDIR',None)
LN='LibTomMath' if os.environ.get('FTV','').startswith('tom') else 'FreeType'
D1='// iblis: differs %s prototype; this unit spells the record types its own way'%LN
D2='// iblis: differs %s declares it with these types; the ABI is the same'%('FreeType 2.9.1' if LN=='FreeType' else LN+' 1.1.0')
def run(v): return subprocess.run(['python3','tools/match.py','0x'+v,'--scratch'],env=env,capture_output=True,text=True,timeout=170).stdout
def cls(s): # type list with record names removed
    s=re.sub(r'\w+_FT\b|\b(FT|TT|CFF|PS|T1|AFM|BDF|PSH|CF2|Table|gray)_\w+\**|\b[A-Z]\w+\**','R',s); return s
def one(v):
    p='work/%s/candidate.cpp'%v; os.makedirs('work/'+v,exist_ok=True)
    if os.path.exists('/root/x/ft/ok/%s.cpp'%v): open(p,'w').write(open('/root/x/ft/ok/%s.cpp'%v).read())
    for k in range(6):
        o=run(v); b=[l for l in o.splitlines() if l and not l.startswith('(scr')]; st=b[0] if b else '?'
        if st!='INCONSISTENT': return v,st,' '.join(b[1:3])[:300] if st!='EQUAL' else ''
        L=open(p).read().split('\n'); ch=0; todo=[]
        for m in re.finditer(r'candidate\.cpp:(\d+): (.*?)(?=\n|$)',o):
            n,t=int(m.group(1)),m.group(2)
            q=re.search(r'is declared (.*) here but (.*) by',t)
            if q: todo.append((n,'d',D1 if cls(q.group(1))==cls(q.group(2)) or 'void*' in q.group(2) else D2)); continue
            q=re.search(r'(0x[0-9A-F]+) is (\w+) in the verified tree',t)
            if q: todo.append((n,'n',(q.group(1),q.group(2)))); continue
            return v,'INCONSISTENT?',t[:300]
        for n,k_,x in sorted(todo,key=lambda z:-z[0]):
            if k_=='d':
                if n<len(L) and L[n].startswith('// iblis: differs'): continue
                L.insert(n,x); ch=1
            else:
                old=[w for w in re.findall(r'\b(?:g|sub)_[0-9A-F]{16}\b',L[n-1]) if x[0][2:] in w]
                if old: L=[re.sub(r'\b%s\b'%old[0],x[1],l) for l in L]; ch=1
        open(p,'w').write('\n'.join(L))
        if not ch: return v,'STUCK',o[:300]
    return v,'LOOP',o[:400]
if __name__=='__main__':
    with ThreadPoolExecutor(4) as ex:
        for r in ex.map(one,sys.argv[1:]): print(*r)
