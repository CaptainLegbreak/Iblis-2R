"""arrsweep.py VAs : turns local __m128 variables of a near miss into arrays of one, singly, together and in random groups; prints what gets nearer"""
import sys,re,os,random,json; sys.path.insert(0,'/root/s/perm')
os.chdir('/home/claude/iblis-2r')
from perm import evalb,Target,markers
DE=re.compile(r'(?P<ind>[ \t]*)(?:const\s+)?(?P<ty>__m128i?|__m128d|float|int)\s+(?P<n>[A-Za-z_]\w*)\s*(?:=\s*(?P<e>[^;]*))?;')
def fend(s,i):
    d=0
    while i<len(s):
        if s[i]=='{': d+=1
        elif s[i]=='}':
            d-=1
            if d<0: return i
        i+=1
    return len(s)
def cands(s,all_=False):
    r=[]
    for m in DE.finditer(s):
        if s[:m.start()].count('{')-s[:m.start()].count('}')<1: continue
        if not m['ty'].startswith('__m128'): continue
        # skip struct members
        o=s.rfind('{',0,m.start()); h=s[max(0,o-160):o]
        if re.search(r'\b(struct|union)\b[^;{}()]*$',h): continue
        r.append(m)
    return r
def conv(s,ms):
    for m in sorted(ms,key=lambda m:-m.start()):
        e=fend(s,m.end()); n=m['n']; rest=s[m.end():e]
        rest=re.sub(r'(?<![\w.>])'+n+r'\b(?!\s*\()',n+'[0]',rest)
        dec=f"{m['ind']}{m['ty']} {n}[1];"+(f"\n{m['ind'].split(chr(10))[-1]}{n}[0] = {m['e']};" if m['e'] else '')
        s=s[:m.start()]+dec+rest+s[e:]
    return s
def run(v):
    f=f'queue/attempted/{v}/best.cpp'
    for g in (f'work/{v}/permbest.cpp',):
        if os.path.exists(g): f=g
    s=open(f).read(); ms=cands(s)
    if not ms: return
    random.seed(1); L=[()]+[(m,) for m in ms]+[tuple(ms)]+[tuple(x for x in ms if x is not m) for m in ms]
    while len(L)<min(80,2**len(ms)): L.append(tuple(m for m in ms if random.random()<.5))
    L=L[:80]; T=[]; 
    for c in L:
        t=conv(s,c)
        if t not in T: T.append(t)
    d='/root/s/perm/w/a'+v; os.makedirs(d,exist_ok=True); os.makedirs('/tmp/arr',exist_ok=True)
    try: TT=Target('0x'+v); dr=markers(f); r=[]
    except Exception as x: print(v,'skip',x); return
    for i in range(0,len(T),40): r+=evalb(TT,d,T[i:i+40],dr)
    b=min(range(len(T)),key=lambda i:r[i]); 
    if r[b]<r[0]-1e-6 or r[b]==0: open(f'/tmp/arr/{v}.cpp','w').write(T[b]); print(v,'was',round(r[0],2),'now',round(r[b],2),flush=True)
    else: print(v,'same',round(r[0],2),flush=True)
if __name__=='__main__':
    for v in sys.argv[1:]:
        try: run(v)
        except Exception as x: print(v,'error',repr(x)[:80],flush=True)
