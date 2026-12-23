import sys
exec(open("/home/claude/gen/cb5.py").read().split("if __name__==")[0])
v='1410F0E70'; R=gens(v)
s=common(v,'1417363A0',['14005F380','1400DD520','1400DD500','1404D5C50','1404D5C50'],R,'bgs.protocol.presence.v1.PresenceListener')
# second callable class, other table
i=s.index('// The held callable; one class'); j=s.index('// blz::function')
one=s[i:j]; two=one.replace('Impl_','Impl2_').replace('1417363A0','14171B3A8').replace('00000001404D5C50','00000001400DD4D0')
s=s[:j]+two+s[j:]
c=re.search(r'    template <int nMessage>\n    Function_.*?\n    \}\n',s,re.S)[0]
s=s.replace(c,c+c.replace('Impl_','Impl2_'))
A=H[H.index('struct CallableInfo'):H.index('extern const char g_00000001417E1428')].replace('141228470',v+'C').replace('struct Function_'+v+'C','struct Callback_'+v).replace('Function_'+v+'C(const Function_'+v+'C&','Callback_'+v+'(const Callback_'+v+'&')
A=A.replace("    Callback_"+v+"(const","    __forceinline Callback_"+v+"(const")
s+=A+f'''// The handler object that the channel's target keeps for one message.
struct Handler_{v}
{{
    const void* pVtbl;                      // 0x00
    unsigned int nService;                  // 0x08
    unsigned int nMethod;                   // 0x0C
    Callback_{v} tCallback;           // 0x10

    __forceinline Handler_{v}(const void* p, unsigned int service, unsigned int method, const Callback_{v}& tCallback_) : pVtbl(p), nService(service), nMethod(method), tCallback(tCallback_) {{}}
    static void* operator new(unsigned long long nSize) noexcept {{ return GetAllocator()->Allocate(nSize, 0x10); }}
}};

template <unsigned int nService, unsigned int nMethod>
__forceinline void Subscribe_{v}(int nChannel, const void* pVtbl, const Function_{v}& tCallback)
{{
    if (Channel_1410F8740* pChannel = g_0000000141EBC5B8.pSink->GetChannel(nChannel))
    {{
        if (Target_1410F8740* pTarget = pChannel->GetTarget())
            sub_000000014114D8B0(pTarget, ((unsigned long long)nService << 32) | 0x80000000u | nMethod, pTarget, new Handler_{v}(pVtbl, nService, nMethod, (const Callback_{v}&)tCallback));
    }}
}}

extern const char g_00000001417E0B58[];   // 0x00000001417E0B58
extern const char g_00000001417E0B68[];   // 0x00000001417E0B68
void sub_00000001410F2370();   // 0x00000001410F2370
struct List_1410F26C0;
class Visitor_1410F26C0
{{
public:
    void sub_00000001410F26C0(List_1410F26C0* pList);   // 0x00000001410F26C0
}};
void sub_00000001412AD7E0(unsigned int nChannel);   // 0x00000001412AD7E0

'''+regfn(v,1,R[0])+f'''struct Account_1410EF200
{{
    char aUnknown0[8];
    int nChannelId;                         // 0x08
}};
struct Session_1410EF200
{{
    char aUnknown000[0x148];
    Account_1410EF200* pAccount;            // 0x148
}};
struct Context_1410EF200
{{
    char aUnknown00[0xB8];
    Session_1410EF200* pSession;            // 0xB8
}};
struct Owner_{v}
{{
    void* pUnknown0;                        // 0x00
    Context_1410EF200* pContext;            // 0x08

    int GetChannelId() const {{ return pContext->pSession->pAccount->nChannelId; }}
    void sub_0000000{v}(unsigned int nChannel);
}};

// 0x0000000{v}
void Owner_{v}::sub_0000000{v}(unsigned int nChannel)
{{
    sub_00000001412AD7E0(nChannel);
    Register1_{v}(nChannel);
    Subscribe_{v}<0x890AB85F, 1>(GetChannelId(), g_00000001417E0B58, Function_{v}((Impl_{v}<1>*)nullptr, &sub_00000001410F2370, this));
    void (Visitor_1410F26C0::*pfnVisit)(List_1410F26C0*) = &Visitor_1410F26C0::sub_00000001410F26C0;
    Subscribe_{v}<0x890AB85F, 2>(GetChannelId(), g_00000001417E0B68, Function_{v}((Impl2_{v}<2>*)nullptr, *(void (**)())&pfnVisit, this));
}}
'''
svc.w(v,'a0',s)
P="__forceinline void* AllocFrom(IAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlign)\n{\n    return pAllocator->Allocate(nSize, nAlign);\n}\n"
svc.w(v,'a1',s.replace('struct UIntHashNode',P+'struct UIntHashNode',1).replace('return GetAllocator()->Allocate(nSize, 0x10);','return AllocFrom(GetAllocator(), nSize, 0x10);'))
