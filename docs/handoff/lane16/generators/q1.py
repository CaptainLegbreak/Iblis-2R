import itertools,re,sys; sys.path.insert(0,'/root/s/tx'); import n1
V='1409B5FC0'
REF='''// Holds a counted object.
struct Ref_X
{
    Shared_0000000140614050* pShared;       // 0x00

    __forceinline Ref_X() : pShared(nullptr) {}
    __forceinline Ref_X(const Ref_X& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline Ref_X(Ref_X&& t) : pShared(nullptr) { *this = (Ref_X&&)t; }
    __forceinline Ref_X& operator=(Ref_X&& t)
    {
        Shared_0000000140614050* pOld = pShared;
        pShared = t.pShared;
        t.pShared = pOld;
        sub_000000014061D0E0((SharedRef_0000000140614050*)&t, nullptr);
        return *this;
    }
    __forceinline ~Ref_X()
    {
        Shared_0000000140614050* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
    __forceinline Shared_0000000140614050* operator->() const { return pShared; }
};

struct Text_X;
Text_X* sub_00000001407E4900(void* pText, const char* szText);   // 0x00000001407E4900
// A shared text.
struct Raw_X
{
    Shared_0000000140614050* p;             // 0x00

    __forceinline ~Raw_X()
    {
        if (p)
            p->Release();
    }
};
struct Text_X
{
    Ref_X tRef;                             // 0x00

    __forceinline Text_X() {}
    __forceinline Text_X(const Text_X& t) : tRef(t.tRef) {}
    __forceinline Text_X(Text_X&& t) : tRef((Ref_X&&)t.tRef) {}
    @CT@
    __forceinline const char* Data() const { return tRef.pShared ? tRef->Data() : nullptr; }
    __forceinline unsigned int Length() const { return tRef.pShared ? tRef->Length() : 0; }
};
'''
CT=['''__forceinline explicit Text_X(const char* sz)
    {
        if (sz && *sz)
        {
            Raw_X tRaw;
            tRef = (Ref_X&&)sub_00000001407E4900(&tRaw, sz)->tRef;
        }
    }
''']
def base(V,ct=0):
    S=n1.S
    a=S.index('typedef void* (*AllocHook'); b=S.index('// The characters of a shared text, after')
    c=S.index("struct Ref;\n"); d=S.index('struct SharedRef_0000000140614050\n'); e=S.index('// The slash that ends')
    h=S[:a]+S[b:c]+S[d:e]+REF.replace('@CT@',CT[ct])
    return h.replace('#include <emmintrin.h>\n','').replace('_X','_'+V)
B='''
struct String_000000014005D060
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18
};
struct StringArray_14005CB40
{
    String_000000014005D060* pData;         // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
unsigned int sub_0000000140614010(Rec_140614010** ppRec);   // 0x0000000140614010
void sub_0000000140BC6CC0(char* szOut, unsigned long long nSize, const char* szPath);   // 0x0000000140BC6CC0
unsigned long long sub_0000000140BC6FB0(char* szDest, unsigned long long nUnused, const char* szBase, const char* szTarget);   // 0x0000000140BC6FB0

// Copies a text into a buffer of n bytes, always ending it.
static inline unsigned long long Copy_X(char* szTo, unsigned long long n, const char* szFrom)
{
    const unsigned long long nLength = strlen(szFrom);
    if (n)
    {
        @CP@
        memcpy(szTo, szFrom, nCopy);
        szTo[nCopy] = 0;
    }
    return nLength;
}
static inline bool IsSlash_X(char c) { return c == '/' || c == '\\\\'; }
// Tells whether a path begins at a root or a drive.
static inline bool IsWhole_X(const char* sz)
{
    @WH@
}
struct Mounts_140800250
{
    unsigned char pad00[0x58];
    StringArray_14005CB40 tPaths;           // 0x58

    Text_X sub_0000000140800250(const Text_X& tPath, SharedRef_0000000140614050* pFound) const;   // 0x0000000140800250
    Text_X sub_00000001409B5FC0(const Text_X& tPath, SharedRef_0000000140614050* pFound) const;
};

// The real path of a path: a whole one is first taken from the first of the folders that it's below.
// 0x00000001409B5FC0
Text_X Mounts_140800250::sub_00000001409B5FC0(const Text_X& tPath, SharedRef_0000000140614050* pFound) const
{
    if (tPath.Length() == 0)
        return tPath;
    if (IsWhole_X(tPath.Data()))
    {
        char szRest[0x30C];
        char szWhole[0x30C];
        Copy_X(szRest, sizeof(szRest), tPath.Data());
        sub_0000000140BC6CC0(szWhole, sizeof(szWhole), tPath.Data());
        @FOR@
        {
            sub_0000000140BC6FB0(szRest, sizeof(szRest), p->pData, szWhole);
            if (strlen(szRest) < sub_0000000140614010((Rec_140614010**)&tPath))
                return sub_0000000140800250(Text_X(szRest), pFound);
        }
    }
    return sub_0000000140800250(tPath, pFound);
}
'''
def gen():
    for (ci,c),(wi,w),(fi,f),t in itertools.product(
      enumerate(['const unsigned long long nCopy = nLength < n - 1 ? nLength : n - 1;','unsigned long long nCopy = n - 1;\n        if (nLength < nCopy)\n            nCopy = nLength;']),
      enumerate(['return IsSlash_X(sz[0]) || (sz[0] && sz[1] == \':\' && IsSlash_X(sz[2]));','if (IsSlash_X(*sz))\n        return true;\n    return *sz && sz[1] == \':\' && IsSlash_X(sz[2]);']),
      enumerate(['for (const String_000000014005D060 *p = tPaths.pData, *pEnd = p + tPaths.nCount; p != pEnd; ++p)','const String_000000014005D060* pEnd = tPaths.pData + tPaths.nCount;\n        for (const String_000000014005D060* p = tPaths.pData; p != pEnd; ++p)']),(0,1)):
        s=base(V)+B.replace('_X','_'+V).replace('@CP@',c).replace('@WH@',w).replace('@FOR@',f)
        s=s.replace('#include <atomic>\n','#include <atomic>\n#include <string.h>\n').replace('unsigned int sub_0000000140614010','struct Rec_140614010;\nunsigned int sub_0000000140614010').replace('_X','_'+V)
        if t: s=s.replace('                return sub_0000000140800250(Text_1409B5FC0(szRest), pFound);','            {\n                const Text_1409B5FC0 tRest(szRest);\n                return sub_0000000140800250(tRest, pFound);\n            }')
        yield '%d%d%d%d'%(ci,wi,fi,t),s
