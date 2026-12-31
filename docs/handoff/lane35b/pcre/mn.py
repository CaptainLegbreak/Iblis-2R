# mn.py name src goal out 'edits json'.. : shrink an edit set found by sa.py while the score stays; drops __restrict first
import sys,json; a=sys.argv[:]; sys.argv=['sa.py',a[1],a[2],'/dev/null','1','m%d'%__import__('os').getpid()]
exec(open('/root/pcre/sa.py').read().split("if __name__=='__main__'")[0])
goal=float(a[3])
if __name__=='__main__':
    import random
    with P(4) as ex:
        best=None
        for j in a[5:]:
            for t in range(4):
                S=set(tuple(x) for x in json.loads(j)); 
                while 1:
                    C=sorted(S); random.shuffle(C); C.sort(key=lambda x:{'r':0,'p':0,'n':1,'l':1}[x[0]])
                    R=list(ex.map(one,[frozenset(S-{x}) for x in C])); ok=[x for x,r in zip(C,R) if r[0]>=goal]
                    if not ok: break
                    # try dropping several at once
                    if len(ok)>1 and one(frozenset(S-set(ok)))[0]>=goal: S-=set(ok)
                    else: S.discard(ok[0])
                w=sum({'r':3,'p':3,'n':1,'l':1}[x[0]] for x in S)
                if best is None or w<best[0]: best=(w,S); print(w,json.dumps(sorted(S)),[T[i].strip()[:60] for _,i,_ in sorted(S)],flush=True); open(a[4],'w').write(build(S))
