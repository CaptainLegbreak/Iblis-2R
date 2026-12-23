import io,contextlib
with contextlib.redirect_stdout(io.StringIO()):
    import cb10
    from cb10 import *
go=cb10._go
import struct
from sd import img
def slots(t,n=5): return ['%016X'%(x-0x7ff76c4c0000+0x140000000) for x in struct.unpack('<%dQ'%n,bytes(img.read(int(t,16)-0x140000000,8*n)))]
M=['Destroy(int nFlags)','Invoke()','GetInfo(PayloadInfo_14008F8C0* pInfo) const','MoveTo(void* pWhere)','CopyTo(void* pWhere) const']
def spec(src,Tn,fns):
    out=''
    seen={}
    for f,t in fns:
        for m,a in zip(M,slots(t)):
            out+='template <> void Callable_%s<%s_%s>::%s;   // 0x%s\n'%(N,f,N,m,a)
    return out
def full(s,fns):
    sp=spec(s,A[N],fns)
    k=s.index('__declspec(noreturn) void sub_00000001413995E0')
    return s[:k]+sp+'\n'+s[k:]
if __name__=='__main__':
    s=full(s,[('Fn30',T[0]),('Fn58',T[1]),('Handler',T[3]),('FnD0',T[4]),('FnF8',T[5])])
    s=s.replace('    virtual void Destroy(int nFlags);\n    virtual void Invoke() = 0;','    virtual void Destroy(int nFlags);   // 0x000000014005F380\n    virtual void Invoke() = 0;')
    show([],s,5); print(open('/root/out.'+N).read()[:900]); open('/root/cbw1.cpp','w').write(s)
