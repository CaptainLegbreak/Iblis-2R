import sys,os,glob; os.environ.setdefault('MASK','1')
sys.path.insert(0,'/root/pcre'); from clib import *; from concurrent.futures import ProcessPoolExecutor as P
R='/home/claude/iblis-2r/queue/'
def f(n):
    try:
        import one as O
    except BaseException: pass
def st(va): return [s for s in ('matched','submitted','claimed','attempted') if glob.glob(R+s+'/%s*'%va)]
L=[]
for n,a in sorted(G.FN.items(),key=lambda x:x[1]):
    v='%09X'%a if a>0xffffffff else '%X'%a
    s=st('%X'%a)
    if 'matched' in s or 'submitted' in s: continue
    L.append((n,'%X'%a,s))
print(len(G.FN),len(L))
for x in L: print(*x)
