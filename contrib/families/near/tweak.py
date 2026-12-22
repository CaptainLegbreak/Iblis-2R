# tweak.py VA TWIN : hill-climb numeric edits of n0.cpp (constants, paddings) towards the original
import os as _o,sys as _s;_D=_o.path.dirname(_o.path.abspath(__file__));_R=_o.path.abspath(_D+'/../../..');_s.path[:0]=[_D,_R+'/tools'];_o.makedirs(_R+'/work/_near',exist_ok=True)
import sys,re,subprocess,os
0; os.chdir(_R)
from nport import dis,F
v,t=sys.argv[1:3]; V,Tw=int(v,16),int(t,16); p='work/%s/'%v
env=dict(os.environ); env.pop('TMPDIR',None); N=[0]
def run(s):
    N[0]+=1; f=p+'tw.cpp'; open(f,'w').write(s)
    r=subprocess.run(['python3','tools/match.py','0x'+v,'--scratch','--src',f],capture_output=True,text=True,env=env).stdout
    r=re.sub(r'^\(scratch.*\n','',r)
    for _ in range(6):   # wrong markers and prototypes are repaired on the way
        m=re.search(r'(\S+) is marked 0x([0-9a-f]+) but the original uses 0x([0-9a-f]+)',r)
        if m and '0x'+m[2].upper().zfill(16) in s and 0x140001000<=int(m[3],16)<0x142200000:
            a,b=m[2].upper().zfill(16),m[3].upper().zfill(16); s=s.replace(a,b)
        else:
            m=re.search(r'is declared (.+?) here but (.+?) by its def',r) if 'INCONSISTENT' in r else None
            if not m: break
            a=re.findall(r'[A-Za-z_]\w*',m[1]); b=re.findall(r'[A-Za-z_]\w*',m[2]); d=[(x,y) for x,y in zip(a,b) if x!=y]
            if len(a)!=len(b) or not d or any(re.search(r'\b%s\b'%y,s) for x,y in d): break
            for x,y in d: s=re.sub(r'\b%s\b'%x,y,s)
        open(f,'w').write(s); N[0]+=1
        r=re.sub(r'^\(scratch.*\n','',subprocess.run(['python3','tools/match.py','0x'+v,'--scratch','--src',f],capture_output=True,text=True,env=env).stdout)
    if r.startswith('EQUAL'): sc=0
    elif 'INCONSISTENT' in r: sc=1
    elif (m:=re.search(r'(\d+) byte\(s\) differ',r)): sc=2+int(m[1])
    elif (m:=re.search(r'ours is (\d+) bytes, the original is (\d+)',r)): sc=1000+abs(int(m[1])-int(m[2]))
    elif 'marked' in r: sc=500
    else: sc=5000
    return sc,s,r
num=lambda x:[int(n,0) for n in re.findall(r'0x[0-9a-f]+|(?<![\w])\d+\b',re.sub(r'\[rip.*?\]','',x))]
pairs=set()
for i,j in zip(dis(Tw,F[Tw]),dis(V,F[V])):
    if i.mnemonic[0]=='j' or i.mnemonic=='call' and i.op_str[0]=='0': continue
    a,b=num(i.op_str),num(j.op_str)
    if len(a)==len(b): pairs|={(x,y) for x,y in zip(a,b) if x!=y}
def lits(n): 
    return r'(?<![\w.])(?:0[xX]0*%X|%d)(?:[uU]?[lL]{0,2})?(?![\w.])'%(n,n)
def own(s,pos):
    m=None
    for m2 in re.finditer(r'\b(?:struct|class|union)\s+(\w+)[^;{(]*\{',s):
        if m2.start()<=pos: m=m2
    if not m or m[1].endswith('_'+v) or m[1].endswith(v): return s
    n=re.sub(r'_[0-9A-Fa-f]{5,16}$','',m[1])+'_'+v
    return s if re.search(r'\b%s\b'%n,s) else re.sub(r'\b%s\b'%m[1],n,s)
def cands(s):
    code=lambda i: '//' not in s[s.rfind('\n',0,i)+1:i]
    for a,b in sorted(pairs):
        for m in re.finditer(lits(a),s,re.I):
            if code(m.start()): yield own(s[:m.start()]+('0x%X'%b if b>9 else str(b))+s[m.end():],m.start())
    dl={b-a for a,b in pairs if abs(b-a)<0x4000}
    for m in re.finditer(r'\bchar\s+\w+\s*\[([^\]]+)\]\s*;',s):
        if not code(m.start()): continue
        for d in sorted(dl,key=abs):
            try: z=eval(m[1],{})
            except Exception: continue
            if z+d<0: continue
            if z+d==0: e=s[:m.start()]+s[m.end():]
            else: e=s[:m.start(1)]+'0x%X'%(z+d)+s[m.end(1):]
            yield own(e,m.start())
    # a padding where there was none, before a member
    for m in re.finditer(r'\n([ \t]+)(?!char|virtual|static|//|return|\w+\()([\w:<>*& ]+?[ *&])(\w+)(\[[^\]]*\])?;',s):
        st=s[:m.start()]; k=max(st.rfind('\nstruct '),st.rfind('\nclass '),st.rfind('\nunion '))
        if k<0 or '\n}' in st[k:]: continue
        for d in sorted(x for x in dl if x>0): yield own(s[:m.start()]+'\n%schar padAdded%d[0x%X];'%(m[1],m.start(),d)+s[m.start():],m.start())
s=open(p+'n0.cpp').read(); best=run(s)
while best[0]>1 and N[0]<int(os.environ.get('MAX','160')):
    nxt=None; seen=set()
    for c in cands(best[1]):
        if c in seen or N[0]>=int(os.environ.get('MAX','160')): continue
        seen.add(c); r=run(c)
        if r[0]<best[0]: nxt=r; break
    if not nxt: break
    best=nxt
open(p+'n1.cpp','w').write(best[1])
print(v,t,'score',best[0],'runs',N[0],pairs if best[0]>1 else '',best[2][:230].replace('\n',' ') if best[0] else 'EQUAL',flush=True)
