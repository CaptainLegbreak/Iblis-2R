# the original changed one byte at a time (and a register field at a time): the recorded source must stop matching
import sys,os,random,json; root,v=sys.argv[1],sys.argv[2]; sys.path.insert(0,root+'/tools'); os.chdir(root)
from common import *
import match,pgo
img=Image(settings()['image']); a=int(v,16)-BASE; size=next(e['size'] for k,e in match.functions().items() if int(k,16)==int(v,16)); FL=set()
_read=img.read; P={}
def read(off,n):
    b=bytearray(_read(off,n))
    for o,x in P.items():
        if off<=o<off+n: b[o-off]=x
    return bytes(b)
img.read=read
_c=match.compile_unit; memo={}
def cu(p,o,*r,**k):
    key=(open(p,'rb').read(),str(r),str(k))
    if key not in memo:
        res=_c(p,o,*r,**k); memo[key]=(res,open(o,'rb').read() if os.path.exists(o) else None)
    res,d=memo[key]
    if d is not None: open(o,'wb').write(d)
    return res
match.compile_unit=cu
src='/tmp/sa/gf_%s/candidate.cpp'%v; os.makedirs(os.path.dirname(src),exist_ok=True); open(src,'w').write(open('/mnt/project-files/d2r/lane13/stackroom/%s.cpp'%v).read())
r=match.run_build('0x'+v,src,img,False,'unit'); print(v,size,'base',r['status'],[str(x)[:90] for x in (r.get('pgo') or [])][:6])
import time; t0=time.time(); random.seed(3); c={}; al=[(o,x) for o in range(size) for x in (1,8,0x10,0x40)]; random.shuffle(al)
import struct
_pd=next(x for x in img.secs if x[0]==".pdata"); _d=_read(_pd[1],_pd[2]); U=[struct.unpack_from('<III',_d,k) for k in range(0,len(_d)-11,12) if a<=struct.unpack_from('<I',_d,k)[0]<a+size]
xs=[(u-a+j,1) for b,e,u in U for j in range(4+2*(_read(u+2,1)[0]))]; xs+=[(u-a+4+2*(n+n%2)+4+j,8) for b,e,u in U for n in [_read(u+2,1)[0]] if _read(u,1)[0]>>3 in(1,2,3) for j in range(2)]; print('unwind records',len(U),'flips',len(xs)); al=xs+al
for o,x in al:
    if time.time()-t0>float(sys.argv[3]): break
    P.clear(); P[a+o]=_read(a+o,1)[0]^x
    try: r=match.run_build('0x'+v,src,img,False,'unit')
    except Exception as e: r=dict(status='EXC '+type(e).__name__)
    c[r['status']]=c.get(r['status'],0)+1
    if r['status']=='EQUAL': print('  EQUAL at +%#x ^%#x'%(o,x), [str(z)[:80] for z in r.get('pgo') or []][:4], r.get('homeslot'))
print('  ',c)
