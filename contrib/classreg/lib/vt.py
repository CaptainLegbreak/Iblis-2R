# common: table-driven variants; usage in a module: from vt import go; go(v,b,V)
import sys; sys.path[:0]=[__import__('os').path.dirname(__import__('os').path.abspath(__file__))]
from var import *
from concurrent.futures import ThreadPoolExecutor
def go(v,b,V):
    a=sys.argv[1:]
    if a and a[0]=='show': print(show(v,b,sum((V[x] for x in a[1:]),[]))); return
    if a and a[0]=='keep':
        s=b
        for x,y in sum((V[x] for x in a[1:]),[]): assert x in s; s=s.replace(x,y)
        open(f'{R}/work/{v}/candidate.cpp','w').write(s); print('kept'); return
    def o(c):
        try: r=show(v,b,sum((V[x] for x in c.split() if x!='-'),[]))
        except AssertionError as e: return c,'NOT FOUND',e
        L=r.split('\n'); return c,L[0],sum(l[:2] in(' -',' +') for l in L)
    with ThreadPoolExecutor(4) as ex:
        for r in ex.map(o,a or ['-']+list(V)): print('%-22s'%r[0],*r[1:],flush=True)
