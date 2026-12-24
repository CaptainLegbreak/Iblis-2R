# index: every direct call/lea in the Debug .text by linear scan per .pdata function (chained parts merged)
import struct,pickle,bisect,re,collections,sys
im=open('dbg.img','rb').read(); T0,T1=0x1000,0x1000+0x5b7e072; P0,P1=0xb8a2000,0xb8a2000+0x481aac
F=[]
for i in range(P0,P1-11,12):
    a,b,u=struct.unpack_from('<III',im,i)
    if a: F.append((a,b))
F.sort(); st=[f[0] for f in F]
def fn(a):
    i=bisect.bisect_right(st,a)-1
    return F[i][0] if i>=0 and a<F[i][1] else None
def thunk(a):
    return a+5+struct.unpack_from('<i',im,a+1)[0] if im[a]==0xE9 else a
