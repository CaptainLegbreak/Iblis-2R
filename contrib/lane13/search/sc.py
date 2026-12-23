import sys,os
ARGS=sys.argv; sys.argv=ARGS[:1]; sys.path.insert(0,'/root/s/perm')
from evalf import *
from concurrent.futures import ProcessPoolExecutor
def one(v):
    try:
        s=open(R+'/queue/attempted/%s/best.cpp'%v,errors='replace').read(); return v,ev(v,[s])[0]
    except Exception as e: return v,9998
if __name__=='__main__':
    L=open(ARGS[1]).read().split(); O=open(ARGS[2],'a')
    with ProcessPoolExecutor(4) as ex:
        for v,d in ex.map(one,L,chunksize=4): print(v,d,file=O,flush=True)
    print('done',file=O,flush=True)
