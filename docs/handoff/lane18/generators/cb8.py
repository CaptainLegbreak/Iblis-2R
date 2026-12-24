import sys
exec(open("/home/claude/gen/cb5.py").read().split("if __name__==")[0])
v='14106CB90'; R=gens(v)
s=common(v,'14162FAC8',['14005F160','1400C5D10','1400C5CF0','1404D5C50','1404D5C50'],R,'bgs.protocol.presence.v1.PresenceListener')
# second callable class, other table
i=s.index('// The held callable; one class'); j=s.index('// blz::function')
one=s[i:j]; two=one.replace('Impl_','Impl2_').replace('14162FAC8','14162FAC8').replace('00000001404D5C50','00000001400C5CC0')
s=s[:j]+two+s[j:]
c=re.search(r'    template <int nMessage>\n    Function_.*?\n    \}\n',s,re.S)[0]
s=s.replace(c,c+c.replace('Impl_','Impl2_'))
A=H[H.index('struct CallableInfo'):H.index('extern const char g_00000001416F3DE0')].replace('1411A3C00',v+'C').replace('struct Function_'+v+'C','struct Callback_'+v).replace('Function_'+v+'C(const Function_'+v+'C&','Callback_'+v+'(const Callback_'+v+'&')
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
    if (Channel_1410743A0* pChannel = g_0000000141DCD1E8.pSink->GetChannel(nChannel))
    {{
        if (Target_1410743A0* pTarget = pChannel->GetTarget())
            sub_00000001410C9270(pTarget, ((unsigned long long)nService << 32) | 0x80000000u | nMethod, pTarget, new Handler_{v}(pVtbl, nService, nMethod, (const Callback_{v}&)tCallback));
    }}
}}

extern const char g_00000001416F3520[];   // 0x00000001416F3520
extern const char g_00000001416F3530[];   // 0x00000001416F3530
void sub_000000014106E090();   // 0x000000014106E090
struct List_14106E3E0;
class Visitor_14106E3E0
{{
public:
    void sub_000000014106E3E0(List_14106E3E0* pList);   // 0x000000014106E3E0
}};
void sub_0000000141228C90(unsigned int nChannel);   // 0x0000000141228C90

'''+regfn(v,1,R[0])+f'''struct Account_14106AF20
{{
    char aUnknown0[8];
    int nChannelId;                         // 0x08
}};
struct Session_14106AF20
{{
    char aUnknown000[0x148];
    Account_14106AF20* pAccount;            // 0x148
}};
struct Context_14106AF20
{{
    char aUnknown00[0xB8];
    Session_14106AF20* pSession;            // 0xB8
}};
struct Owner_{v}
{{
    void* pUnknown0;                        // 0x00
    Context_14106AF20* pContext;            // 0x08

    int GetChannelId() const {{ return pContext->pSession->pAccount->nChannelId; }}
    void sub_0000000{v}(unsigned int nChannel);
}};

// 0x0000000{v}
void Owner_{v}::sub_0000000{v}(unsigned int nChannel)
{{
    sub_0000000141228C90(nChannel);
    Register1_{v}(nChannel);
    Subscribe_{v}<0x890AB85F, 1>(GetChannelId(), g_00000001416F3520, Function_{v}((Impl_{v}<1>*)nullptr, &sub_000000014106E090, this));
    void (Visitor_14106E3E0::*pfnVisit)(List_14106E3E0*) = &Visitor_14106E3E0::sub_000000014106E3E0;
    Subscribe_{v}<0x890AB85F, 2>(GetChannelId(), g_00000001416F3530, Function_{v}((Impl2_{v}<2>*)nullptr, *(void (**)())&pfnVisit, this));
}}
'''
svc.w(v,'a0',s)
P="__forceinline void* AllocFrom(IAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlign)\n{\n    return pAllocator->Allocate(nSize, nAlign);\n}\n"
svc.w(v,'a1',s.replace('struct UIntHashNode',P+'struct UIntHashNode',1).replace('return GetAllocator()->Allocate(nSize, 0x10);','return AllocFrom(GetAllocator(), nSize, 0x10);'))
