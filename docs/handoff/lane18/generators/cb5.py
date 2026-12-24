import sys
src=open('/home/claude/gen/cb3.py').read().split("if __name__")[0]
exec(src)
from atom import W
H=open(Q+'1411A3C00/candidate.cpp').read()
def common(v,vt,m,R,title):
    s=open(W+'14109EF60/c3.cpp').read().replace('14109EF60',v)
    s=s[:s.index('void sub_000000014109F9A0()')]
    s=s.replace(re.search(r'Registers the methods of (\S+) on',s)[1],title)
    s=re.sub(r'extern const char g_00000001417\w+\[\d+\];.*\n',''.join(f'extern const char g_0000000{r[0]}[{len(r[1])+1}];   // 0x0000000{r[0]}\n' for r in R),s)
    s=s.replace('00000001416A0E80','0000000'+vt)
    k=s.index('template <int nMessage>\nstruct Impl_'); a,b=s[:k],s[k:]
    for l,x in zip(('Destroy(int nFlags);','Invoke();','GetInfo(void* pInfo) const;','MoveTo(void* pWhere);','CopyTo(void* pWhere) const;'),m):
        b=re.sub(r'(virtual void '+re.escape(l)+r'   // 0x)\w+',lambda q:q[1]+'0000000'+x,b,1)
    s=a+b
    # the event sink also hands out channels
    i=s.index('struct EventSink_'); j=s.index('extern EventSinkHolder')
    s=s[:i]+f'''struct Target_1410743A0;
struct Channel_1410743A0
{{
    virtual Target_1410743A0* GetTarget();
}};
struct EventSink_{v}
{{
    virtual void AddListener(unsigned int nChannel, unsigned int nHash, const Service_{v}& tService);
    virtual void AddService(unsigned int nChannel, unsigned int nHash, const Service_{v}& tService);
    virtual Channel_1410743A0* GetChannel(int nChannel);   // 0x10
}};
struct EventSinkHolder {{ EventSink_{v}* pSink; }};
'''+s[j:]
    al=H[H.index('struct IAllocator\n'):H.index('struct CallableInfo')]
    k=s.index('struct UIntHashNode'); s=s[:k]+al+s[k:]
    s+='void sub_00000001410C9270(Target_1410743A0* pTarget, unsigned long long nId, void* pUnused, void* pData);   // 0x00000001410C9270\n'
    return s
ST=lambda v:f'''
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

// The handler object that the channel's target keeps for one message.
struct Handler_{v}
{{
    const void* pVtbl;                      // 0x00
    unsigned int nService;                  // 0x08
    unsigned int nMethod;                   // 0x0C
    unsigned long long aCallback[5];        // 0x10

    __forceinline Handler_{v}(const void* p, unsigned int service, unsigned int method, Function_{v}& tCallback) : pVtbl(p), nService(service), nMethod(method)
    {{
        aCallback[0] = 1;
        sub_000000014006E5A0((Storage_14006E5A0*)aCallback, (Storage_14006E5A0*)&tCallback);
    }}
    static void* operator new(unsigned long long nSize) noexcept {{ return GetAllocator()->Allocate(nSize, 0x10); }}
}};

template <unsigned int nService, unsigned int nMethod>
__forceinline void Subscribe_{v}(int nChannel, const void* pVtbl, Function_{v}&& tCallback)
{{
    if (Channel_1410743A0* pChannel = g_0000000141DCD1E8.pSink->GetChannel(nChannel))
    {{
        if (Target_1410743A0* pTarget = pChannel->GetTarget())
            sub_00000001410C9270(pTarget, ((unsigned long long)nService << 32) | 0x80000000u | nMethod, pTarget, new Handler_{v}(pVtbl, nService, nMethod, tCallback));
    }}
}}

'''
if __name__=='__main__':
    v='1410B7B10'; R=gens(v)
    s=common(v,'14162FAC8',['14005F160','1400C5D10','1400C5CF0','1404D5C50','1404D5C50'],R,'bgs.protocol.challenge.v1.ChallengeListener')
    s+=ST(v)
    P=[('1410B8370','1416FFA00',0x71240e35,12),('1410B8400','1416FF9F0',0x71240e35,10),('1410B8490','1416FFA10',0x71240e35,5),('1410B86D0','1416FFA50',0xbbda171f,3)]
    pro=''.join(f'extern const char g_0000000{p[1]}[];   // 0x0000000{p[1]}\n' for p in P)
    pro+='''struct SlotArray_00000001410B8370;
void sub_00000001410B8370(SlotArray_00000001410B8370* pArray, void* pArg);   // 0x00000001410B8370
struct Owner_1410B8400;
struct Visitor_1410B8400;
void sub_00000001410B8400(Owner_1410B8400* pThis, Visitor_1410B8400* pVisitor);   // 0x00000001410B8400
void sub_00000001410B8490();   // 0x00000001410B8490
struct Owner_1410B86D0;
struct Visitor_1410B86D0;
void sub_00000001410B86D0(Owner_1410B86D0* pThis, Visitor_1410B86D0* pVisitor);   // 0x00000001410B86D0
void sub_000000014123DB00(unsigned int nChannel);   // 0x000000014123DB00
void sub_000000014123C450(unsigned int nChannel);   // 0x000000014123C450

'''
    s+=pro+regfn(v,1,R[0])
    s+=f'''struct Owner_{v}
{{
    void sub_0000000{v}(unsigned int nChannel);
}};

// 0x0000000{v}
void Owner_{v}::sub_0000000{v}(unsigned int nChannel)
{{
    sub_000000014123DB00(nChannel);
    sub_000000014123C450(nChannel);
    Register1_{v}(nChannel);
'''+''.join(f'    Subscribe_{v}<0x{h:08X}, {m}>(nChannel, g_0000000{t}, Function_{v}((Impl_{v}<{k}>*)nullptr, (void (*)())&sub_0000000{f}, this));\n' for k,(f,t,h,m) in enumerate(P,1))+'}\n'
    svc.w(v,'a0',s)
