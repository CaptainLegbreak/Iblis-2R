# pvb.py VA gen.py REGEX(bytes, python regex on hex-less bytes) : groups variants by the bytes that REGEX captures (group 1)
import sys,os,re,importlib.util,collections
os.environ.pop('TMPDIR',None); sys.path.insert(0,'/root/s/perm'); import perm
from multiprocessing import Pool
va=sys.argv[1]; rx=re.compile(eval("rb'''"+sys.argv[3]+"'''"),re.S)
def job(a):
    i,ch=a; d='/root/s/pvb/%s/%d'%(va,i); os.makedirs(d,exist_ok=True); ps=[]
    for k,(l,t) in enumerate(ch):
        p=f'{d}/v{k}.cpp'; open(p,'w').write(t); ps.append(p)
    r=perm.compile_units(ps); out=[]
    for p,(l,t) in zip(ps,ch):
        o=r.get(p); b=b''
        if o: b=o if isinstance(o,bytes) else open(o,'rb').read()
        out.append((l,p,' | '.join(m.group(1).hex() for m in list(rx.finditer(b))[:4]) if b else 'FAIL'))
    return out
if __name__=='__main__':
    sp=importlib.util.spec_from_file_location('g',sys.argv[2]); g=importlib.util.module_from_spec(sp); sp.loader.exec_module(g)
    seen=set(); it=[]
    for l,t in g.gen():
        if t not in seen: seen.add(t); it.append((l,t))
    ch=[(i,it[i:i+24]) for i in range(0,len(it),24)]; G=collections.defaultdict(list)
    with Pool(4) as p:
        for x in p.imap(job,ch):
            for l,q,h in x: G[h].append((l,q))
    for h,v in sorted(G.items(),key=lambda z:-len(z[1])): print(len(v),h,[str(l) for l,_ in v[:4]],v[0][1])
