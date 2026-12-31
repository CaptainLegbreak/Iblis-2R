# ex3.py name src lo hi : single edits on lines lo..hi, all scores
import sys; a=sys.argv[:]; sys.argv=['sa.py',a[1],a[2],'/dev/null','1','e3x']
exec(open('/root/pcre/sa.py').read().split("if __name__=='__main__'")[0])
if __name__=='__main__':
    U=[u for u in sorted(set(cands())) if int(a[3])<=u[1]<=int(a[4])]
    with P(4) as ex: R=list(ex.map(one,[frozenset({u}) for u in U]))
    for u,r in zip(U,R): print(u,r[:2],T[u[1]].strip()[:70])
