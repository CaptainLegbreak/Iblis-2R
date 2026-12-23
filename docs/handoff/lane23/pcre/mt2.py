# mt2.py name modes...: like mt.py but with the scratch copy of the tools (/root/mt: jump-table patch, init_frame entry); keeps equal ones in /root/pcre/wait
import sys,json,subprocess,os; sys.path.insert(0,'/root/pcre'); import gen as G, specs
from concurrent.futures import ThreadPoolExecutor
env=dict(os.environ,IBLIS_CHAT='2r-l23w'); env.pop('TMPDIR',None); os.makedirs('/root/pcre/wait',exist_ok=True)
def go(a):
    n,m=a; va='%X'%G.FN[n]; t=G.gen(n,modes=m,**specs.base(n,m))[0]; p='/root/mt/work/%s.cpp'%va; open(p,'w').write(t)
    r=subprocess.run(['python3','tools/match.py','0x'+va,'--src',p,'--scratch'],cwd='/root/mt',env=env,capture_output=True,text=True).stdout.splitlines()
    r=[l for l in r if not l.startswith('(scratch')]
    if r and r[0]=='EQUAL': open('/root/pcre/wait/%s.cpp'%va,'w').write(t)
    return va,n,r[0] if r else '?',' '.join(l for l in r[1:] if 'data' not in l[:7] and 'function ' not in l[:12])[:500]
A=[]; v=sys.argv[1:]; CL=json.load(open('/root/pcre/climb.json'))
while v:
    n=v.pop(0); m=json.loads(v.pop(0)) if v and v[0][0]=='{' else CL.get(n,[0,0,{}])[2]
    A.append((n,m))
with ThreadPoolExecutor(4) as ex:
    for r in ex.map(go,A): print(*r)
