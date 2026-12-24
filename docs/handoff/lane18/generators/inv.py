from atom import w,W
import itertools
B=open('/home/claude/iblis-2r/queue/matched/141200280/candidate.cpp').read()
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
i=B.index('// The reply message, built empty'); j=B.index('struct Service_141200280')
def mk(va,vt,dtor,flds,order,kind='ByValue(pRequest->nKind)'):
    s=B[:i]+f'''// The reply message, built empty on the stack.
struct Reply_141200280
{{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
{flds}
    Reply_141200280() : pVtbl(g_00000001417086A0), pMetadata(nullptr)
    {{
        sub_00000001406A3620();
{order}    }}
    ~Reply_141200280() {{ sub_000000014123D400(this); }}
}};

'''+B[j:]
    s=rep(s,'ByValue(pRequest->nKind)',kind)
    return s.replace('00000001417086A0','0000000'+vt).replace('000000014123D400','0000000'+dtor).replace('141200280',va)
if __name__=='__main__':
    va='141196DB0'
    F='''    void* p18;                              // 0x18
    const void* pText20;                    // 0x20
    unsigned long long n28;                 // 0x28
'''
    F2='''    void* p18;                              // 0x18
    const void* pText20;                    // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
'''
    h='        aHasBits[0] = 0;\n        nCachedSize = 0;\n'; p='        p18 = nullptr;\n'; t='        pText20 = g_0000000141CFBD30;\n'; n='        n28 = 0;\n'; n2='        n28 = 0;\n        n2C = 0;\n'
    k=0
    for (f,nn) in ((F,n),(F2,n2)):
        for o in itertools.permutations([h,p,t,nn]):
            w(va,f'a{k:02d}',mk(va,'1416E4538','14113AD90',f,''.join(o))); k+=1
