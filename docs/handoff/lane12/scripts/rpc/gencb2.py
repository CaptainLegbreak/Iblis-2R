import io,contextlib,sys,os
with contextlib.redirect_stdout(io.StringIO()):
    from cb11 import *
s=open('/root/cbc_s1.cpp').read()
def rp(a,b):
    global s
    assert a in s,a; s=s.replace(a,b)
i=s.index('#define RPC_ASSERT'); j=s.index('struct Object_'+N); s=s[:i]+'// iblis: differs its matched body ignores the three arguments every caller passes\n\n'+s[j:]
rp('int nLine);   // 0x00000001413995E0\n// iblis','int nLine);   // 0x00000001413995E0\n// iblis')
i=s.index('// Installs the request')
s=s[:i]+'''// Installs the request's callbacks: tCallback is what the answer goes to, over transport.
// 0x0000000%s
void Object_%s::Start(ITransport_%s* transport, Payload_1413832F0& tCallback)
{
    IPayload_14008F8C0* callback = tCallback.Get();
    if (callback)
    {
        if (transport)
        {
            Handler_%s tHandler(tCallback, transport);
            tCallback30 = Payload_1413832F0(Fn30_%s());
            tCallback58 = Payload_1413832F0(Fn58_%s());
            tCallback80 = tHandler;
            tCallbackD0 = FnD0_%s();
            tCallbackF8 = FnF8_%s();
            return;
        }
        sub_00000001413995E0("ASSERT(transport)", "D:\\\\jenkins\\\\workspace\\\\diablo2_pipeline\\\\src\\\\lib\\\\Rpc\\\\include\\\\Rpc\\\\Transport.h", 0x14B);
    }
    sub_00000001413995E0("ASSERT(callback)", "D:\\\\jenkins\\\\workspace\\\\diablo2_pipeline\\\\src\\\\lib\\\\Rpc\\\\include\\\\Rpc\\\\Transport.h", 0x14A);
}
'''%((N,)*8)
rp('    // Owns the storage','\n    // Owns the storage')
rp('template <typename F> struct Callable_%s : '%N,'// One function object behind that interface.\ntemplate <typename F> struct Callable_%s : '%N)
rp('struct Fn30_%s {}; '%N,'\n// The captureless callbacks.\nstruct Fn30_%s {}; '%N); rp('}; struct','};\nstruct')
rp('struct ITransport_%s;\nstruct Handler'%N,'struct ITransport_%s;\n\n// The function object a finished request calls: the caller\'s callback and the transport.\nstruct Handler'%N)
rp('template <> void Callable_%s<Fn30_%s>::Destroy'%(N,N),'\ntemplate <> void Callable_%s<Fn30_%s>::Destroy'%(N,N))
base=s
import re
def make(v):
    t=[ '%016X'%x[2] for x in gencb.leas(v) if x[1]=='rax']
    s=base; k=s.index('template <> void'); e=s.index('\n__declspec(noreturn)')
    sp=spec(None,None,[('Fn30',t[0]),('Fn58',t[1]),('Handler',t[3]),('FnD0',t[4]),('FnF8',t[5])])
    s=s[:k]+sp+s[e:]
    return s.replace(N,v)
if __name__=='__main__':
    for v in sys.argv[1:]:
        d='/home/claude/iblis-2r/work/'+v; os.makedirs(d,exist_ok=True); open(d+'/candidate.cpp','w').write(make(v))
