import itertools,sys; sys.path.insert(0,'/root/s/tx'); from has import H
def gen():
    v='1407E4D20'
    HD='''#include <atomic>

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    std::atomic<int> nRefs;                 // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the length in 30 bits, and the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them
};
'''+H(v,'Shared_0000000140614050',tx='p->aText').replace('const char* Data_1407E4D20(const Shared','char* Data_1407E4D20(Shared').replace('bool HasText_1407E4D20(const ','bool HasText_1407E4D20(').replace('    const char* pText = nullptr;','    char* pText = nullptr;').replace('*(const char* const*)','*(char**)')+'''
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
extern Shared_0000000140614050* g_0000000141E2A1F8;   // 0x0000000141E2A1F8
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

@S@// Empties a text: in place when nobody else shares it, by taking the shared empty text otherwise.
// 0x00000001407E4D20
void sub_00000001407E4D20(SharedRef_0000000140614050* pText)
{
    if (HasText_1407E4D20(pText->pShared))
    {
        if (pText->pShared->nRefs.load(@M@) == 1)
        {
            @Z@ = 0;
            SetLength_1407E4D20(pText->pShared, 0);
        }
        else
            sub_000000014061D0E0(pText, g_0000000141E2A1F8);
    }
}
'''
    A='''    char* pText = p->aText;
    if (p->nLength < 0)
        pText = *(char**)pText;
'''
    def S(b): return '__forceinline void SetLength_1407E4D20(Shared_0000000140614050* p, int nNew)\n{\n'+A+b+'    p->nLength = (p->nLength & 0xC0000000) | (nNew & 0x3FFFFFFF);\n}\n\n'
    S=[S('    unsigned int nOld = p->nLength & 0x3FFFFFFF;\n    for (int i = nOld; i - nNew > 1; )\n    {\n        --i;\n        pText[i] = 0;\n    }\n'),
       S('    int nOld = p->nLength & 0x3FFFFFFF;\n    while (nOld - nNew > 1)\n    {\n        --nOld;\n        pText[nOld] = 0;\n    }\n'),
       S('    for (int i = p->nLength & 0x3FFFFFFF; i > nNew + 1; )\n        pText[--i] = 0;\n'),
       S('    unsigned int nOld = p->nLength & 0x3FFFFFFF;\n    int nExtra = nOld - nNew;\n    while (nExtra > 1)\n    {\n        --nOld;\n        pText[nOld] = 0;\n        --nExtra;\n    }\n')]
    for m,(zi,z),(si,s) in itertools.product(('std::memory_order_relaxed','std::memory_order_acquire'),enumerate(('*Data_1407E4D20(pText->pShared)','Data_1407E4D20(pText->pShared)[0]')),enumerate(S)):
        yield '%s%d%d'%(m[18:20],zi,si),HD.replace('@S@',s).replace('@M@',m).replace('@Z@',z)
