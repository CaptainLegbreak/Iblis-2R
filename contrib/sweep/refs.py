# refs.py ADDR... : open functions whose code refers (lea) to all the addresses; size and status
import sys,struct,re,os,json,bisect; sys.path.insert(0,os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..','tools'))
from common import *
img=Image(settings()['image'])
tx=[x for x in img.secs if x[0]=='.text'][0]; code=img.read(tx[1],tx[2]); b=BASE+tx[1]
F=json.load(open('build/functions.json'))['functions']; L=[(int(f[0],16),f[1]) for f in F]
L.sort(); S=[x[0] for x in L]
T=[int(x,16) for x in sys.argv[1:]]; hit={}
for m in re.finditer(rb'[\x48\x4c]\x8d[\x05\x0d\x15\x1d\x25\x2d\x35\x3d]',code):
    i=m.start()
    if i+7>len(code): break
    t=b+i+7+struct.unpack('<i',code[i+3:i+7])[0]
    if t in T:
        k=bisect.bisect_right(S,b+i)-1; hit.setdefault(L[k],set()).add(t)
for (va,sz),h in sorted(hit.items(),key=lambda x:x[0][1]):
    if len(h)==len(T):
        v='%X'%va; st=next((d for d in('matched','submitted','claimed') if os.path.exists('queue/%s/%s'%(d,v)) or os.path.exists('queue/%s/%s.json'%(d,v))),'open')
        print(v,sz,st)
