import sys; sys.path.insert(0,'/root/pcre'); from clib import *
from concurrent.futures import ProcessPoolExecutor as P
exec(open(sys.argv[3]).read()); n,src=sys.argv[1:3]
def one(a):
    r=score(n,a[1],'sw%d'%os.getpid()); o=Obj('/tmp/cl/%X.sw%d.obj'%(G.FN[n],os.getpid()))
    d=markers('/tmp/cl/%X.sw%d.cpp'%(G.FN[n],os.getpid()))[0]; f=[x for x,v in d.items() if v==G.FN[n]][0]; q=[x for x in o.functions() if x['name']==f][0]
    D=bytes(o.sections[q['sec']-1]['data'][q['value']:])
    return r[:2],'len in r14' if b'\x44\x8d\x34\x45\x02' in D else 'len in r15' if b'\x44\x8d\x3c\x45\x02' in D else '?', 'guard' if b'\x83\xff\x01' in D or b'\x83\xfe\x01' in D else ''
if __name__=='__main__':
    X=V(open(src).read())
    with P(4) as ex:
        for a,r in zip(X,ex.map(one,X)): print(r,a[0])
