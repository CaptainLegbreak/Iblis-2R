# shuf.py name [json modes] [N]: shuffle order of declarations and helper definitions, look for a better score
import sys,json,random; from clib import *; import specs
from concurrent.futures import ProcessPoolExecutor as P
def parts(t):
    b=re.split(r'\n\n(?=(?:static|//|\w)[^\n]*(?:\n[^\n]*)?\n?\{)',t); return b
def mut(t,seed):
    r=random.Random(seed); L=t.split('\n')
    # contiguous extern/prototype block: units = line + its differs/define partners
    idx=[i for i,l in enumerate(L) if re.search(r'\);   // 0x|^extern .*// 0x',l) and l[0]!=' ' and not l.startswith('//')]
    if len(idx)>1:
        a,b=idx[0],idx[-1]; U=[]; cur=[]
        for l in L[a:b+1]:
            cur.append(l)
            if re.search(r'// 0x[0-9A-F]{16}$',l): U.append(cur); cur=[]
        # comment lines 'differs' belong to the previous one
        V=[]
        for u in U:
            while u and u[0].startswith('// iblis: differs') and V: V[-1].append(u.pop(0))
            V.append(u)
        if not any('typedef' in l or '#undef' in l for u in V for l in u): r.shuffle(V); L[a:b+1]=[l for u in V for l in u]+cur
    return '\n'.join(L)
def one(a):
    n,t,s=a; return s,score(n,mut(t,s) if s else t,'sh%d'%s)
if __name__=='__main__':
    n=sys.argv[1]; M=json.loads(sys.argv[2]) if len(sys.argv)>2 else {}; N=int(sys.argv[3]) if len(sys.argv)>3 else 40
    t=G.gen(n,modes=M,**specs.base(n,M))[0]
    with P(4) as ex: R=list(ex.map(one,[(n,t,s) for s in range(N)]))
    import collections; print(collections.Counter(r[1] for r in R).most_common(8)); print(max(R,key=lambda r:r[1][0]))
