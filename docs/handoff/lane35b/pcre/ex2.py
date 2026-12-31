# ex2.py name src [startedits] : histogram of single edits by score, with positions
import sys; a=sys.argv[:]; sys.argv=['sa.py',a[1],a[2],'/dev/null','1','e2x']
exec(open('/root/pcre/sa.py').read().split("if __name__=='__main__'")[0])
import collections
if __name__=='__main__':
    B=frozenset(tuple(x) for x in json.loads(a[3])) if len(a)>3 else frozenset()
    U=sorted(set(cands())); S=[B]+[B^{u} for u in U]
    with P(4) as ex: R=list(ex.map(one,S,chunksize=2))
    print('base',R[0]); H=collections.defaultdict(list)
    for s,r in zip(S[1:],R[1:]): H[r[0]].append(sorted(s-B)[0] if s-B else '-')
    for k in sorted(H,reverse=True)[:12]: print(k,len(H[k]),' '.join('%s%d%s'%x if x!='-' else x for x in H[k][:40]))
