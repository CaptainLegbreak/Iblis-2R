from mk import *
from nm import *
def opl(V,build,save='h',show=1500,N=5,extra=None):
    ALL={}
    for o in itertools.chain.from_iterable(itertools.combinations(['-e','-k','-s','-f','-a'],r) for r in range(N)):
        for w in (0,1):
            try: s=chain(build(o,w))
            except AssertionError as e: continue
            for n,t in (extra(s) if extra else [('',s)]): ALL.setdefault(t,(o,w,n))
    print(len(ALL)); test(V,[(n,q) for q,n in ALL.items()],show,save)
