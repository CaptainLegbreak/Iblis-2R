# whatever the image looks like, the pass may only change paddings and branch lengths: random padding at every loop head it may pad
import sys; sys.argv=[sys.argv[0]]+sys.argv[1:]
import importlib.util,random,collections,difflib,os
sp=importlib.util.spec_from_file_location('seq','/tmp/sa/seq.py'); q=importlib.util.module_from_spec(sp); sp.loader.exec_module(q)
from multiprocessing import Pool
ltcg=q.ltcg; S=q.S; B=ltcg._bare_pad; OUT=[]
def cmp(obj,f,o2):
    c1=obj.sections[f['sec']-1]; c2=o2.sections[f['sec']-1]
    e1=obj.extent(f)[2]; e2=o2.extent(f)[2]
    r1={x[0]+k for x in c1['relocs'] for k in range(4)}; r2={x[0]+k for x in c2['relocs'] for k in range(4)}
    A=q.seq(c1['data'],f['value'],e1,r1); Bq=q.seq(c2['data'],f['value'],e2,r2)
    ka=[(m,'j' if o.startswith('->') else o) for m,o,_,_ in A]; kb=[(m,'j' if o.startswith('->') else o) for m,o,_,_ in Bq]
    mp={}; odd=[]
    for t,i1,i2,j1,j2 in difflib.SequenceMatcher(None,ka,kb,autojunk=False).get_opcodes():
        if t=='equal': mp.update((i1+k,j1+k) for k in range(i2-i1))
        else: odd.append((t,A[i1:i2],Bq[j1:j2]))
    bad=0; ln=0; sh=0
    for i,j in mp.items():
        if A[i][1].startswith('->'):
            x=int(A[i][1][2:]); y=int(Bq[j][1][2:]) if Bq[j][1].startswith('->') else -1
            while x not in mp and x<len(A): x+=1
            if mp.get(x,len(Bq))!=y: bad+=1
            ln+=Bq[j][3]>A[i][3]; sh+=Bq[j][3]<A[i][3]
            if A[i][0]!=Bq[j][0]: bad+=1
            # not longer than needed
    return odd,bad,ln,sh,len(Bq)
def strip(obj,fsym,mf,drops,hoisted=False):
    r=S(obj,fsym,mf,drops,hoisted)
    if r[0] is not None:
        b0=cmp(obj,fsym,r[0])
        for k in range(6):
            rnd=random.Random('%s%d'%(fsym['name'],k)); C={}; used=[0]
            def bp(at,image,p=(1,.5,.5,.3,.8,1)[k]):
                n=-at%16; c=C.setdefault(at,rnd.random()<p); used[0]+=bool(c and n); return n if c else 0
            ltcg._bare_pad=bp
            try: x=S(obj,fsym,mf,drops,hoisted)
            except Exception as e: OUT.append(('EXC',repr(e)[:200])); x=(None,)
            ltcg._bare_pad=B
            if x[0] is None: OUT.append(('none',used[0])); continue
            c=cmp(obj,fsym,x[0]); OUT.append(('odd' if [ (t,[y[:2] for y in a],[y[:2] for y in b]) for t,a,b in c[0]]!=[(t,[y[:2] for y in a],[y[:2] for y in b]) for t,a,b in b0[0]] or c[1]!=b0[1] else 'same',used[0],c[2],c[3],c[1]))
    return r
ltcg.strip=strip
def f(v):
    OUT.clear()
    try: s=q.match.run_build('0x'+v,'queue/matched/%s/candidate.cpp'%v,q.img,False,'unit')['status']
    except Exception as e: s='EXC'+repr(e)[:80]
    return v,s,list(OUT)
if __name__=='__main__':
    L=[l.split('/')[2] for l in open('/tmp/sa/loops.lst')]; random.seed(int(sys.argv[2])); L=random.sample(L,int(sys.argv[1])); c=collections.Counter()
    with Pool(2) as P:
        for v,s,o in P.imap_unordered(f,L):
            for x in o:
                c[x[0]]+=1; c['padded layouts']+=x[0]!='EXC' and x[1]>0
                if len(x)>2: c['lengthened']+=x[2]; c['shortened']+=x[3]; c['misplaced']+=x[4]
                if x[0] in('odd','EXC'): print(v,s,x,flush=True)
    print(c)
