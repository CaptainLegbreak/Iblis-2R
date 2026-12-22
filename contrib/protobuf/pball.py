"""compile every generated file under each inlining profile; per function, which profiles give the image's bytes"""
import os,sys
H=os.path.dirname(os.path.abspath(__file__));R=os.path.dirname(os.path.dirname(H));W=os.environ.get('PB_WORK',R+'/work/protobuf')   # see README.md
sys.path.insert(0,H)
import sys,os,json,collections,time
sys.path.insert(0,H)
import pbc,pbcmp
from multiprocessing import Pool
B=W+'/'
PROF={'ltcg':(),'plain':('IBLIS_PLAIN',),'read':('IBLIS_PLAIN','IBLIS_READ'),'loc':('IBLIS_LOCAL',),
'con':('IBLIS_LOCAL','IBLIS_CONST'),
'conS':('IBLIS_LOCAL','IBLIS_CONST','IBLIS_MSG_SIZE=__declspec(noinline)'),
'locSC':('IBLIS_LOCAL','IBLIS_SHCTOR=__forceinline','IBLIS_SHDTOR=__forceinline','IBLIS_MSG_TOARRAY=__forceinline','IBLIS_MSG_READ=__forceinline','IBLIS_MSG_SIZE=__forceinline'),
'locNC':('IBLIS_LOCAL','IBLIS_CTOR=__declspec(noinline)','IBLIS_DTOR=__declspec(noinline)','IBLIS_MSG_SIZE=__declspec(noinline)','IBLIS_MSG_TOARRAY=inline','IBLIS_MSG_READ=inline'),
'locNS':('IBLIS_LOCAL','IBLIS_SHCTOR=__declspec(noinline)','IBLIS_SHDTOR=__declspec(noinline)','IBLIS_PLAIN'),

'locI':('IBLIS_LOCAL','IBLIS_MSG_SIZE=__forceinline','IBLIS_MSG_TOARRAY=__forceinline','IBLIS_MSG_READ=__forceinline'),
'conI':('IBLIS_LOCAL','IBLIS_CONST','IBLIS_MSG_SIZE=__forceinline','IBLIS_MSG_TOARRAY=__forceinline','IBLIS_MSG_READ=__forceinline'),

'mut':(),
'mutP':('IBLIS_PLAIN',),
'mutR':('IBLIS_READ',),
'inl':('IBLIS_MSG_READ=inline','IBLIS_MSG_TOARRAY=inline')}
def one(a):
    f,pn=a;o=B+'obj/%s.%s.obj'%(f.replace('/','_'),pn)
    if os.path.exists(o): os.remove(o)
    t='pl' if pn[:3] in('loc','con') else 'pm' if pn[:3]=='mut' else 'pt'
    ok,out=pbc.cl(B+t+'/'+f+'.pb.cc',o,PROF[pn],(B+'ov',B+t))
    if not ok: return f,pn,None,'\n'.join(l for l in out.split('\n') if 'error' in l)[:400]
    _,r=pbcmp.main(o,f+'.proto')
    return f,pn,[(va,n,x[:4]+(x[5],) if x else None) for va,n,x in r],''
if __name__=='__main__':
    os.makedirs(B+'obj',exist_ok=True)
    fs=sorted(os.path.relpath(os.path.join(d,x),B+'pt')[:-6] for d,_,z in os.walk(B+'pt') for x in z if x.endswith('.pb.cc'))
    ps=sys.argv[1].split(',') if len(sys.argv)>1 else list(PROF)
    res=collections.defaultdict(dict);t=time.time()
    with Pool(3) as p:
        for f,pn,r,e in p.imap_unordered(one,[(f,q) for f in fs for q in ps]):
            if r is None: print('FAIL',f,pn,e[:300]);continue
            for va,n,x in r: res[va].setdefault('name',n);res[va][pn]=x
    old=json.load(open(B+'all.json')) if '+' in sys.argv else {}
    for va,r in old.items():
        for q,x in r.items():
            if q not in res[va]: res[va][q]=x
    ps=sorted({q for r in res.values() for q in r if q!='name'})
    json.dump(res,open(B+'all.json','w'))
    c=collections.defaultdict(collections.Counter)
    for va,r in res.items():
        k=r['name'].split('::')[-1];k='ctor' if k=='?' else k
        eq=[q for q in ps if r.get(q) and r[q][0]]
        c[k]['EQ' if eq else 'absent' if not any(r.get(q) for q in ps) else 'diff']+=1
        for q in eq: c[k][q]+=1
    print(round(time.time()-t),'s')
    for k,v in sorted(c.items(),key=lambda x:-sum(x[1].values())): 
        if v['EQ']+v['diff']+v['absent']>3: print(k,dict(v))
    print('total EQ',sum(v['EQ'] for v in c.values()),'of',len(res))
