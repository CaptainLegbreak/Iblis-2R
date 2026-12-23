# similarity of open functions to verified ones, parallel
import sys,os,re,collections,difflib,pickle
sys.path[:0]=['/home/claude/iblis-2r/tools','/home/claude/iblis-2r/contrib/families/near']
os.chdir('/home/claude/iblis-2r')
from img import rd,md
from common import *
from workqueue import *
import multiprocessing as mp
def body(a):
    va,n=a; out=[]
    for i in md.disasm(rd(va,n),va):
        s=i.op_str
        if i.mnemonic[0]=='j' or i.mnemonic=='call': s=re.sub(r'^0x[0-9a-f]+$','T',s)
        s=re.sub(r'\[rip [+-] 0x[0-9a-f]+\]|\[rip\]','[G]',s); out.append(i.mnemonic+' '+re.sub(r'0x[0-9a-f]+|\b\d+\b','N',s))
    return va,out
def grams(b): return {hash(tuple(b[k:k+4])) for k in range(len(b)-3)}
def cmpone(va):
    b=B[va]; c=collections.Counter()
    for g in grams(b):
        l=inv.get(g,())
        if len(l)<400:
            for w in l: c[w]+=1
    best=(0,None)
    n=len(b)
    cand=sorted(c.items(),key=lambda x:-2*x[1]/(n+len(B[x[0]])))[:4]
    for w,_ in cand:
        m=difflib.SequenceMatcher(None,b,B[w],autojunk=False)
        if m.quick_ratio()<=max(best[0],TH): continue
        r=m.ratio()
        if r>best[0]: best=(r,w)
    return best[0],va,best[1]
if __name__=='__main__':
    os.environ['PYTHONHASHSEED']='0'
    TH=float(sys.argv[1]); 
    st=queue_state(); fs=functions()
    done={int(v,16) for v,(s,_) in st.items() if s in('matched','submitted')}
    ok=[(int(v,16),f['size']) for v,f in fs.items() if f['state'] not in NOT_TARGETS and 60<=f['size']<=2500 and st.get(v,('',))[0]!='claimed']
    size=dict(ok)
    with mp.Pool(4) as p: B=dict(p.map(body,ok,chunksize=300))
    inv=collections.defaultdict(list)
    for va in B:
        if va in done:
            for g in grams(B[va]): inv[g].append(va)
    att={int(v,16) for v,(s,_) in st.items() if s=='attempted'}
    ut={int(v,16) for v in untried_chats()}
    todo=[v for v in B if v not in done]
    with mp.get_context('fork').Pool(4) as p: R=p.map(cmpone,todo,chunksize=50)
    R=[(round(r,3),size[v],'%X'%v,'%X'%w,'tried' if v in att else 'untried' if v in ut else 'fresh') for r,v,w in R if w and r>=TH]
    R.sort(reverse=True)
    open('/root/s/sim.txt','w').write('\n'.join(' '.join(map(str,r)) for r in R))
    print(len(R),collections.Counter((int(r[0]*20)/20,r[4]) for r in R))
