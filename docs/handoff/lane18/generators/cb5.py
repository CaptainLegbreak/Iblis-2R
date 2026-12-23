import sys
src=open('/home/claude/gen/cb3.py').read().split("if __name__")[0]
exec(src)
from atom import W
H=open(Q+'141228470/candidate.cpp').read()
def common(v,vt,m,R,title):
    s=open(W+'141123690/c3.cpp').read().replace('141123690',v)
    s=s[:s.index('void sub_00000001411240D0()')]
    s=s.replace(re.search(r'Registers the methods of (\S+) on',s)[1],title)
    s=re.sub(r'extern const char g_00000001417\w+\[\d+\];.*\n',''.join(f'extern const char g_0000000{r[0]}[{len(r[1])+1}];   // 0x0000000{r[0]}\n' for r in R),s)
    s=s.replace('00000001417BD8A0','0000000'+vt)
    k=s.index('template <int nMessage>\nstruct Impl_'); a,b=s[:k],s[k:]
    for l,x in zip(('Destroy(int nFlags);','Invoke();','GetInfo(void* pInfo) const;','MoveTo(void* pWhere);','CopyTo(void* pWhere) const;'),m):
        b=re.sub(r'(virtual void '+re.escape(l)+r'   // 0x)\w+',lambda q:q[1]+'0000000'+x,b,1)
    s=a+b
    # the event sink also hands out channels
    i=s.index('struct EventSink_'); j=s.index('extern EventSinkHolder')
    s=s[:i]+f'''struct Target_1410F8740;
struct Channel_1410F8740
{{
    virtual Target_1410F8740* GetTarget();
}};
struct EventSink_{v}
{{
    virtual void AddListener(unsigned int nChannel, unsigned int nHash, const Service_{v}& tService);
    virtual void AddService(unsigned int nChannel, unsigned int nHash, const Service_{v}& tService);
    virtual Channel_1410F8740* GetChannel(int nChannel);   // 0x10
}};
struct EventSinkHolder {{ EventSink_{v}* pSink; }};
'''+s[j:]
    al=H[H.index('struct IAllocator\n'):H.index('struct CallableInfo')]
    k=s.index('struct UIntHashNode'); s=s[:k]+al+s[k:]
    s+='void sub_000000014114D8B0(Target_1410F8740* pTarget, unsigned long long nId, void* pUnused, void* pData);   // 0x000000014114D8B0\n'
    return s
ST=lambda v:f'''
struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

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
        sub_00000001400781C0((Storage_1400781C0*)aCallback, (Storage_1400781C0*)&tCallback);
    }}
    static void* operator new(unsigned long long nSize) noexcept {{ return GetAllocator()->Allocate(nSize, 0x10); }}
}};

template <unsigned int nService, unsigned int nMethod>
__forceinline void Subscribe_{v}(int nChannel, const void* pVtbl, Function_{v}&& tCallback)
{{
    if (Channel_1410F8740* pChannel = g_0000000141EBC5B8.pSink->GetChannel(nChannel))
    {{
        if (Target_1410F8740* pTarget = pChannel->GetTarget())
            sub_000000014114D8B0(pTarget, ((unsigned long long)nService << 32) | 0x80000000u | nMethod, pTarget, new Handler_{v}(pVtbl, nService, nMethod, tCallback));
    }}
}}

'''
if __name__=='__main__':
    v='14113C150'; R=gens(v)
    s=common(v,'1417363A0',['14005F380','1400DD520','1400DD500','1404D5C50','1404D5C50'],R,'bgs.protocol.challenge.v1.ChallengeListener')
    s+=ST(v)
    P=[('14113C9B0','1417ED020',0x71240e35,12),('14113CA40','1417ED010',0x71240e35,10),('14113CAD0','1417ED030',0x71240e35,5),('14113CD10','1417ED070',0xbbda171f,3)]
    pro=''.join(f'extern const char g_0000000{p[1]}[];   // 0x0000000{p[1]}\n' for p in P)
    pro+='''struct SlotArray_000000014113C9B0;
void sub_000000014113C9B0(SlotArray_000000014113C9B0* pArray, void* pArg);   // 0x000000014113C9B0
struct Owner_14113CA40;
struct Visitor_14113CA40;
void sub_000000014113CA40(Owner_14113CA40* pThis, Visitor_14113CA40* pVisitor);   // 0x000000014113CA40
void sub_000000014113CAD0();   // 0x000000014113CAD0
struct Owner_14113CD10;
struct Visitor_14113CD10;
void sub_000000014113CD10(Owner_14113CD10* pThis, Visitor_14113CD10* pVisitor);   // 0x000000014113CD10
void sub_00000001412C2650(unsigned int nChannel);   // 0x00000001412C2650
void sub_00000001412C0FA0(unsigned int nChannel);   // 0x00000001412C0FA0

'''
    s+=pro+regfn(v,1,R[0])
    s+=f'''struct Owner_{v}
{{
    void sub_0000000{v}(unsigned int nChannel);
}};

// 0x0000000{v}
void Owner_{v}::sub_0000000{v}(unsigned int nChannel)
{{
    sub_00000001412C2650(nChannel);
    sub_00000001412C0FA0(nChannel);
    Register1_{v}(nChannel);
'''+''.join(f'    Subscribe_{v}<0x{h:08X}, {m}>(nChannel, g_0000000{t}, Function_{v}((Impl_{v}<{k}>*)nullptr, (void (*)())&sub_0000000{f}, this));\n' for k,(f,t,h,m) in enumerate(P,1))+'}\n'
    svc.w(v,'a0',s)
