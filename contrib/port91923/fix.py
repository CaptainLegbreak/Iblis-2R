"""fix.py OUT LIST: judge; where only addresses differ, move the markers to what the image uses and judge again"""
import sys,os,re; sys.path.insert(0,os.getcwd()+'/tools')
from common import *
import match
from multiprocessing import Pool
IMG=None; R=re.compile(r'(\S+) is marked (0x[0-9a-f]+) but the original uses (0x[0-9a-f]+)')
def one(v):
    global IMG
    IMG=IMG or Image(settings()['image']); src=os.path.join(ROOT,'queue/matched',v,'candidate.cpp'); d=os.path.join(ROOT,'work/_fix',v); os.makedirs(d,exist_ok=True); p=d+'/candidate.cpp'
    t=open(src,encoding='utf-8',errors='surrogateescape').read(); first=None; n=0
    for it in range(15):
        open(p,'w',encoding='utf-8',errors='surrogateescape').write(t)
        try: r=match.run(va_key(v),p,IMG,log=False)
        except SystemExit as e: r=dict(status='EXIT',problems=[str(e)])
        except Exception as e: r=dict(status='ERROR',problems=[repr(e)])
        s,w=r['status'],' '.join((r.get('problems') or [''])[:3]).replace('\n',' ')
        first=first or s
        m=R.search(w)
        if s!='DIFF' or not m: break
        a,b='%09X'%int(m.group(2),16),'%09X'%int(m.group(3),16)
        if a==v or not a.startswith('14'): break
        if re.search('(?i)'+b,t):      # the right address already names something else: swap them
            t2=re.sub('(?i)'+a,'@@A@@',t); t2=re.sub('(?i)'+b,a,t2); t2=t2.replace('@@A@@',b)
        else: t2=re.sub('(?i)'+a,b,t)
        if t2==t: break
        t=t2; n+=1
    if n and s in('EQUAL','INCONSISTENT'): open(src,'w',encoding='utf-8',errors='surrogateescape').write(t)
    return v,s,'fixed%d'%n if n and s in('EQUAL','INCONSISTENT') else 'as-is%d'%n,w[:300]
if __name__=='__main__':
    out=sys.argv[1]; L=[x.strip() for x in open(sys.argv[2])]; done={l.split(' ',1)[0] for l in open(out)} if os.path.exists(out) else set(); L=[v for v in L if v not in done]; print(len(L),flush=True)
    with Pool(int(os.environ.get('J','3'))) as p, open(out,'a') as f:
        for r in p.imap_unordered(one,L,chunksize=2): f.write(' '.join(r)+'\n'); f.flush()
