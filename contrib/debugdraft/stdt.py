"""stdt.py out lo hi: each near draft under the other C++ standards"""
import sys,json,os,run as RR,judge
from multiprocessing import Pool
done=json.load(open('done.json')); lo,hi=float(sys.argv[2]),float(sys.argv[3])
def one(a):
    v,s,q=a; ps=[]
    for k in ('','17'):
        p=f'/tmp/std/{v}_{k}.cpp'; open(p,'w').write(('// iblis: std:c++%s\n'%k if k else '')+s); ps.append(p)
    o=RR.compile_all(ps); r=[]
    for p in ps:
        try: r.append(round(judge.loose(o[p],p,v)['ratio'],4))
        except Exception: r.append(0)
    return v,r
if __name__=='__main__':
    os.makedirs('/tmp/std',exist_ok=True); X=[]
    for y in json.load(open('best.json')):
        if not lo<=y['ratio']<hi or y['r'] in done or y['osize']>2500: continue
        s=y.get('src') or ''
        if s[:1]=='/' and len(s)<200:
            try: s=open(s).read()
            except Exception: continue
        if 'iblis: std' in s: print('has std',y['r'])
        X.append((y['r'],s,0))
    print(len(X),flush=True)
    with Pool(3,RR.init) as p, open(sys.argv[1],'a') as f:
        for v,r in p.imap_unordered(one,X):
            f.write(json.dumps((v,r))+'\n'); f.flush()
    print('end')
