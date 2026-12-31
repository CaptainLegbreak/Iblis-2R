import sys; a=sys.argv[:]; sys.argv=['sa.py',a[1],a[2],'/dev/null','1','e1x']
exec(open('/root/pcre/sa.py').read().split("if __name__=='__main__'")[0])
if __name__=='__main__':
    U=sorted(set(cands())); S=[frozenset()]+[frozenset({u}) for u in U]; print(len(S),flush=True); T0=time.time()
    with P(4) as ex: R=list(ex.map(one,S,chunksize=2))
    Z=sorted(range(len(S)),key=lambda i:-R[i][0]); print(R[0],time.time()-T0)
    for i in Z[:14]: print(R[i],json.dumps(sorted(S[i])),[T[x[1]].strip()[:60] for x in S[i]])
    open(a[3],'w').write(build(S[Z[0]]))
