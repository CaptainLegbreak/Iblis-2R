# multi.py names...: several forms per function, best result kept in /root/pcre/ok/VA.cpp when equal
import sys,os,re,subprocess; sys.path.insert(0,'/root/pcre'); import gen as G
from concurrent.futures import ThreadPoolExecutor
os.chdir('/home/claude/iblis-2r'); env=dict(os.environ,IBLIS_CHAT='2r-l23w'); env.pop('TMPDIR',None); os.makedirs('/root/pcre/ok',exist_ok=True); os.makedirs('/root/pcre/v',exist_ok=True)
FORMS=[('0',{}),('b',dict(bodies=['*'])),('n',dict(bodies=['*'],nat=True)),('bb',dict(bodies=['**'])),('nn',dict(bodies=['**'],nat=True)),('a',dict(noal=True))]
def one(a):
    n,tag,kw=a; va='%X'%G.FN[n]; p='/root/pcre/v/%s.%s.cpp'%(va,tag)
    try: t=G.gen(n,**kw)[0]
    except Exception as e: return n,va,tag,'GEN',repr(e)[:100]
    open(p,'w').write(t)
    d='/tmp/mv/%s.%s'%(va,tag); os.makedirs(d,exist_ok=True)
    r=subprocess.run(['python3','tools/match.py','0x'+va,'--src',p,'--scratch'],env=env,capture_output=True,text=True).stdout.splitlines()
    r=[l for l in r if not l.startswith('(scratch')]; s=r[0] if r else '?'
    e=[l for l in r if 'error' in l] if s=='COMPILE_ERROR' else r[1:4]
    if s=='EQUAL': open('/root/pcre/%s/%s.cpp'%('hold' if os.environ.get('PH') and '0x100, (type))' in t.replace('0x100),','0x100,') else 'ok',va),'w').write(t)
    return n,va,tag,s,' '.join(e)[:400] if s!='EQUAL' else str(len(t))
if __name__=='__main__':
    names=[a for a in sys.argv[1:] if '=' not in a]; F=[a[2:].split(',') for a in sys.argv[1:] if a.startswith('f=')]; FS=[f for f in FORMS if not F or f[0] in F[0]]
    # one function's forms run one after the other (they share its work folder)
    def go(n): return [one((n,t,k)) for t,k in FS]
    with ThreadPoolExecutor(4) as ex:
        for R in ex.map(go,names):
            print('\n'.join('%s %-34s %-3s %s %s'%(r[1],r[0],r[2],r[3],r[4]) for r in R)); sys.stdout.flush()
