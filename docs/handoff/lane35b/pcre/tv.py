# tv.py name src VARIANTS.py : VARIANTS defines V(t)->[(label,text)]; clib scores; best -> /tmp/tv.cpp
import sys; from clib import *; from concurrent.futures import ProcessPoolExecutor as P
n=sys.argv[1]; t=open(sys.argv[2]).read(); exec(open(sys.argv[3]).read())
def one(a):
    try: return score(n,a[1],'tv%d'%os.getpid())
    except Exception as e: return (0,0,repr(e)[:100])
if __name__=='__main__':
    L=[('base',t)]+V(t)
    with P(4) as ex: R=list(ex.map(one,L))
    for a,b in sorted(zip(R,L),key=lambda x:-x[0][0])[:int(sys.argv[4]) if len(sys.argv)>4 else 99]: print(a,b[0])
    open('/tmp/tv.cpp','w').write(max(zip(R,L),key=lambda x:x[0][0])[1][1])
