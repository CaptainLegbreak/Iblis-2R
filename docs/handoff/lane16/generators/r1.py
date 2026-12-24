"""14078DA50 and 140797CF0"""
import itertools,re,sys; sys.path.insert(0,'/root/s/tx'); import q1
def head(V):
    S=q1.n1.S
    a=S.index('typedef void* (*AllocHook'); b=S.index('// The characters of a shared text, after')
    c=S.index("struct Ref;\n"); d=S.index('struct SharedRef_00000001405A5060\n'); e=S.index('// The slash that ends')
    return (S[:a]+S[b:c]+S[d:e]).replace('#include <emmintrin.h>\n','')
REF='''struct String_1407737E0;
String_1407737E0* sub_00000001407737E0(String_1407737E0* pString, const char* pText);   // 0x00000001407737E0

// A shared text.
struct Text_X
{
    Shared_00000001405A5060* p;             // 0x00

    __forceinline Text_X() : p(nullptr) {}
    __forceinline Text_X(Text_X&& t) @MC@
    __forceinline Text_X& operator=(Text_X&& t)
    {
        Shared_00000001405A5060* pOld = p;
        p = t.p;
        t.p = pOld;
        sub_00000001405AD780((SharedRef_00000001405A5060*)&t, nullptr);
        return *this;
    }
    __forceinline ~Text_X()
    {
@DT@    }
};
struct Raw_X
{
    Shared_00000001405A5060* p;             // 0x00

    __forceinline ~Raw_X()
    {
@DT@    }
};
__forceinline Text_X Make_X(const char* sz)
{
    Raw_X tRaw;
    return Text_X((Text_X&&)*sub_00000001407737E0((String_1407737E0*)&tRaw, sz));
}
'''
MC=[': p(nullptr) { *this = (Text_X&&)t; }',': p(t.p)\n    {\n        t.p = nullptr;\n        sub_00000001405AD780((SharedRef_00000001405A5060*)&t, nullptr);\n    }',': p(t.p) { t.p = nullptr; }']
DT=['        if (p)\n            p->Release();\n','        Shared_00000001405A5060* pOld = p;\n        if (pOld)\n            pOld->Release();\n','''        if (p && (*(std::atomic<int>*)&p->nRefs)-- == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
''']
T1=['''
// Gives the name of a thread pool.
// 0x000000014078DA50
void sub_000000014078DA50(void* pPool, Text_X* pName)
{
    *pName = Make_X("(User Thread Pool)");
}
''','''
// Gives the name of a thread pool.
// 0x000000014078DA50
void sub_000000014078DA50(void* pPool, Text_X* pName)
{
    Text_X tName = Make_X("(User Thread Pool)");
    *pName = (Text_X&&)tName;
}
''']
def gen(V='14078DA50',T=T1):
    for (m,mc),(d,dt),(i,t),r in itertools.product(enumerate(MC),enumerate(DT),enumerate(T),(0,1)):
        s=head(V)+REF.replace('@MC@',mc).replace('@DT@',dt,1).replace('@DT@',DT[r])+t
        yield '%d%d%d%d'%(m,d,i,r),s.replace('_X','_'+V)
