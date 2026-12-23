import sys,os,re,random,collections; sys.path.insert(0,'/tmp/od/tools'); os.chdir('/tmp/od')
from multiprocessing import Pool
from common import *; import match
img=Image(settings()['image']); D='/mnt/project-files/d2r/lane14/static-maps/'
def run(a):
    v,k,w,t=a; d='/tmp/sa/L/%s_%d'%(v,k); os.makedirs(d,exist_ok=True); open(d+'/candidate.cpp','w').write(t)
    try: r=match.run('0x'+v,d+'/candidate.cpp',img,log=False)
    except Exception as e: return v,w,'EXC '+repr(e)[:100],0,0
    return v,w,r['status'],len(r.get('ltcg') or []),len(r.get('pgo') or [])
if __name__=='__main__':
    J=[]; fs=sorted(f for f in os.listdir(D) if re.match('1.*cpp$',f)); random.seed(5)
    for f in random.sample(fs,14):
        t=open(D+f).read(); v=f[:-4]; i=t.index('// 0x%s'%v.zfill(16)); body=t[i+22:]
        M=[m for m in re.finditer(r'"([^"\n]+)"|(?<![\w.])(0x[0-9A-Fa-f]+|\d+)(?![\w.])|\d+\.\d+f',body) if '//' not in body[body.rfind('\n',0,m.start())+1:m.start()]]
        for k,m in enumerate(random.sample(M,min(9,len(M)))):
            x=m.group(0); y='"'+('Z' if x[1]!='Z' else 'Y')+x[2:] if x[0]=='"' else (str(float(x[:-1])*2)+'f' if x.endswith('f') and '.' in x else hex(int(x,0)+1))
            J.append((v,k,'%s -> %s @%d'%(x,y,m.start()),t[:i+22]+body[:m.start()]+y+body[m.end():]))
    c=collections.Counter()
    with Pool(2) as P:
        for v,w,s,a,b in P.imap_unordered(run,J):
            c[s]+=1
            if s in('EQUAL','INCONSISTENT') or s.startswith('EXC'): print(v,w,s,a,b,flush=True)
    print(c)
