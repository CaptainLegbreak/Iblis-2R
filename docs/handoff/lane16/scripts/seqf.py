# seqf.py VA gen.py REGEX(multiline over joined asm) : lists variants whose code matches, best score first
import sys,os,re,importlib.util
os.environ.pop('TMPDIR',None); sys.path.insert(0,'/root/s/perm'); import perm,score
from multiprocessing import Pool
def asm(T,p,obj,dr):
    defs,refs=dr; o=score.Obj(obj); f=score.find(o,defs,T.k)
    if not f: return ''
    sec,a,b=o.extent(f); return '\n'.join(x[1] for x in score.lst(sec['data'][a:b],0))
def job(a):
    va,RX,i,ch=a; d='/root/s/pv/%s/q%d'%(va,i); os.makedirs(d,exist_ok=True); T=score.Target('0x'+va)
    p=d+'/b.cpp'; open(p,'w').write(ch[0][1]); dr=score.markers(p); ps=[]
    for k,(l,t) in enumerate(ch):
        q=f'{d}/v{k}.cpp'; open(q,'w').write(t); ps.append(q)
    r=perm.compile_units(ps); out=[]
    for q,(l,t) in zip(ps,ch):
        try: out.append((score.score(T,q,r[q],dr),bool(re.search(RX,asm(T,q,r[q],dr))),str(l),t))
        except Exception as e: out.append((9999,False,str(l),t))
    return out
SPILLIV=r'add (r\w+), 4\nmov qword ptr \[r[sb]p [+-] 0x\w+\], \1\n'
if __name__=='__main__':
    va,gen=sys.argv[1:3]; RX=sys.argv[3] if len(sys.argv)>3 else SPILLIV
    sp=importlib.util.spec_from_file_location('g',gen); g=importlib.util.module_from_spec(sp); sp.loader.exec_module(g)
    seen=set(); it=[]
    for l,t in g.gen():
        if t not in seen: seen.add(t); it.append((l,t))
    with Pool(4) as p: R=[r for x in p.imap(job,[(va,RX,i,it[i:i+24]) for i in range(0,len(it),24)]) for r in x]
    H=sorted([r for r in R if r[1]],key=lambda r:r[0]); print(os.path.basename(gen),len(R),'ok',sum(r[0]<9999 for r in R),'hits',len(H),[(r[0],r[2]) for r in H[:4]])
    for k,r in enumerate(H[:int(os.environ.get('N','4'))]): open('/tmp/seq_%s_%d.cpp'%(va,k),'w').write(r[3])
