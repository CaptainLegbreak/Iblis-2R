import itertools,re,sys; sys.path.insert(0,'/root/s/tx'); import n1
V='140943370'
REF='''// Holds a counted object.
struct Ref_X
{
    Shared_00000001405A5060* pShared;       // 0x00

    __forceinline Ref_X() : pShared(nullptr) {}
    __forceinline Ref_X(const Ref_X& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline Ref_X(Ref_X&& t) : pShared(nullptr) { *this = (Ref_X&&)t; }
    __forceinline Ref_X& operator=(Ref_X&& t)
    {
        Shared_00000001405A5060* pOld = pShared;
        pShared = t.pShared;
        t.pShared = pOld;
        sub_00000001405AD780((SharedRef_00000001405A5060*)&t, nullptr);
        return *this;
    }
    __forceinline ~Ref_X()
    {
        Shared_00000001405A5060* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
    __forceinline Shared_00000001405A5060* operator->() const { return pShared; }
};

struct Text_X;
Text_X* sub_00000001407737E0(void* pText, const char* szText);   // 0x00000001407737E0
// A shared text.
struct Raw_X
{
    Shared_00000001405A5060* p;             // 0x00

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
            tRef = (Ref_X&&)sub_00000001407737E0(&tRaw, sz)->tRef;
        }
    }
''']
def base(V,ct=0):
    S=n1.S
    a=S.index('typedef void* (*AllocHook'); b=S.index('// The characters of a shared text, after')
    c=S.index("struct Ref;\n"); d=S.index('struct SharedRef_00000001405A5060\n'); e=S.index('// The slash that ends')
    h=S[:a]+S[b:c]+S[d:e]+REF.replace('@CT@',CT[ct])
    return h.replace('#include <emmintrin.h>\n','').replace('_X','_'+V)
B='''
struct String_000000014005D040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18
};
struct StringArray_14005CB50
{
    String_000000014005D040* pData;         // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
unsigned int sub_00000001405A5020(Rec_1405A5020** ppRec);   // 0x00000001405A5020
void sub_0000000140B4C850(char* szOut, unsigned long long nSize, const char* szPath);   // 0x0000000140B4C850
unsigned long long sub_0000000140B4CB40(char* szDest, unsigned long long nUnused, const char* szBase, const char* szTarget);   // 0x0000000140B4CB40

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
struct Mounts_14078F130
{
    unsigned char pad00[0x58];
    StringArray_14005CB50 tPaths;           // 0x58

    Text_X sub_000000014078F130(const Text_X& tPath, SharedRef_00000001405A5060* pFound) const;   // 0x000000014078F130
    Text_X sub_0000000140943370(const Text_X& tPath, SharedRef_00000001405A5060* pFound) const;
};

// The real path of a path: a whole one is first taken from the first of the folders that it's below.
// 0x0000000140943370
Text_X Mounts_14078F130::sub_0000000140943370(const Text_X& tPath, SharedRef_00000001405A5060* pFound) const
{
    if (tPath.Length() == 0)
        return tPath;
    if (IsWhole_X(tPath.Data()))
    {
        char szRest[0x30C];
        char szWhole[0x30C];
        Copy_X(szRest, sizeof(szRest), tPath.Data());
        sub_0000000140B4C850(szWhole, sizeof(szWhole), tPath.Data());
        @FOR@
        {
            sub_0000000140B4CB40(szRest, sizeof(szRest), p->pData, szWhole);
            if (strlen(szRest) < sub_00000001405A5020((Rec_1405A5020**)&tPath))
                return sub_000000014078F130(Text_X(szRest), pFound);
        }
    }
    return sub_000000014078F130(tPath, pFound);
}
'''
def gen():
    for (ci,c),(wi,w),(fi,f),t in itertools.product(
      enumerate(['const unsigned long long nCopy = nLength < n - 1 ? nLength : n - 1;','unsigned long long nCopy = n - 1;\n        if (nLength < nCopy)\n            nCopy = nLength;']),
      enumerate(['return IsSlash_X(sz[0]) || (sz[0] && sz[1] == \':\' && IsSlash_X(sz[2]));','if (IsSlash_X(*sz))\n        return true;\n    return *sz && sz[1] == \':\' && IsSlash_X(sz[2]);']),
      enumerate(['for (const String_000000014005D040 *p = tPaths.pData, *pEnd = p + tPaths.nCount; p != pEnd; ++p)','const String_000000014005D040* pEnd = tPaths.pData + tPaths.nCount;\n        for (const String_000000014005D040* p = tPaths.pData; p != pEnd; ++p)']),(0,1)):
        s=base(V)+B.replace('_X','_'+V).replace('@CP@',c).replace('@WH@',w).replace('@FOR@',f)
        s=s.replace('#include <atomic>\n','#include <atomic>\n#include <string.h>\n').replace('unsigned int sub_00000001405A5020','struct Rec_1405A5020;\nunsigned int sub_00000001405A5020').replace('_X','_'+V)
        if t: s=s.replace('                return sub_000000014078F130(Text_140943370(szRest), pFound);','            {\n                const Text_140943370 tRest(szRest);\n                return sub_000000014078F130(tRest, pFound);\n            }')
        yield '%d%d%d%d'%(ci,wi,fi,t),s
