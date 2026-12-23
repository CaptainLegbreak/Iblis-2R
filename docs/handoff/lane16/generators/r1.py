"""1407FEB70 and 140808E10"""
import itertools,re,sys; sys.path.insert(0,'/root/s/tx'); import q1
def head(V):
    S=q1.n1.S
    a=S.index('typedef void* (*AllocHook'); b=S.index('// The characters of a shared text, after')
    c=S.index("struct Ref;\n"); d=S.index('struct SharedRef_0000000140614050\n'); e=S.index('// The slash that ends')
    return (S[:a]+S[b:c]+S[d:e]).replace('#include <emmintrin.h>\n','')
REF='''struct String_1407E4900;
String_1407E4900* sub_00000001407E4900(String_1407E4900* pString, const char* pText);   // 0x00000001407E4900

// A shared text.
struct Text_X
{
    Shared_0000000140614050* p;             // 0x00

    __forceinline Text_X() : p(nullptr) {}
    __forceinline Text_X(Text_X&& t) @MC@
    __forceinline Text_X& operator=(Text_X&& t)
    {
        Shared_0000000140614050* pOld = p;
        p = t.p;
        t.p = pOld;
        sub_000000014061D0E0((SharedRef_0000000140614050*)&t, nullptr);
        return *this;
    }
    __forceinline ~Text_X()
    {
@DT@    }
};
struct Raw_X
{
    Shared_0000000140614050* p;             // 0x00

    __forceinline ~Raw_X()
    {
@DT@    }
};
__forceinline Text_X Make_X(const char* sz)
{
    Raw_X tRaw;
    return Text_X((Text_X&&)*sub_00000001407E4900((String_1407E4900*)&tRaw, sz));
}
'''
MC=[': p(nullptr) { *this = (Text_X&&)t; }',': p(t.p)\n    {\n        t.p = nullptr;\n        sub_000000014061D0E0((SharedRef_0000000140614050*)&t, nullptr);\n    }',': p(t.p) { t.p = nullptr; }']
DT=['        if (p)\n            p->Release();\n','        Shared_0000000140614050* pOld = p;\n        if (pOld)\n            pOld->Release();\n','''        if (p && (*(std::atomic<int>*)&p->nRefs)-- == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
''']
T1=['''
// Gives the name of a thread pool.
// 0x00000001407FEB70
void sub_00000001407FEB70(void* pPool, Text_X* pName)
{
    *pName = Make_X("(User Thread Pool)");
}
''','''
// Gives the name of a thread pool.
// 0x00000001407FEB70
void sub_00000001407FEB70(void* pPool, Text_X* pName)
{
    Text_X tName = Make_X("(User Thread Pool)");
    *pName = (Text_X&&)tName;
}
''']
def gen(V='1407FEB70',T=T1):
    for (m,mc),(d,dt),(i,t),r in itertools.product(enumerate(MC),enumerate(DT),enumerate(T),(0,1)):
        s=head(V)+REF.replace('@MC@',mc).replace('@DT@',dt,1).replace('@DT@',DT[r])+t
        yield '%d%d%d%d'%(m,d,i,r),s.replace('_X','_'+V)
