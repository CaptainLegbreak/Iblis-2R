// iblis: std:c++17
#include <atomic>
#include <string.h>
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// The characters of a shared text, after their count and length. The count is a std::atomic<int>: the original changes it
// with lock inc [p+8] and lock xadd [p+8].
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them

    __forceinline const char* Data() const
    {
        const char* sz = aText;
        if (nLength >= 0)
            return sz;
        return *(const char* const*)sz;
    }
    __forceinline unsigned int Length() const { return nLength & 0x3FFFFFFF; }
    __forceinline void AddRef() { ++*(std::atomic<int>*)&nRefs; }
    __forceinline void Release()
    {
        if ((*(std::atomic<int>*)&nRefs)-- == 1)
        {
            Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(this, 0);
            else
                sub_0000000140771F10(this, 0);
        }
    }
};
struct Ref;
__declspec(noalias) void sub_0000000140773EC0(Ref* pString);   // 0x0000000140773EC0
void sub_000000014077F0A0(const char* sz);   // 0x000000014077F0A0
struct String_140773B60;
__declspec(noalias) void sub_0000000140773B60(String_140773B60** pString);   // 0x0000000140773B60
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
// The slash that ends a folder's path.
extern const char g_0000000141631240[2];   // 0x0000000141631240
__declspec(noalias) void sub_0000000140773F70(SharedRef_00000001405A5060* pRef, const char* pText, unsigned int nLength);   // 0x0000000140773F70

typedef union __declspec(intrin_type) __declspec(align(16)) __m128i
{
    char m128i_i8[16];
    int m128i_i32[4];
    long long m128i_i64[2];
} __m128i;
extern "C" __m128i _mm_setzero_si128();
extern "C" __m128i _mm_cmpeq_epi8(__m128i vLeft, __m128i vRight);
extern "C" int _mm_movemask_epi8(__m128i vValue);
extern "C" unsigned char _BitScanForward(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanForward)

// The number of characters before the null, sixteen at a time.
static inline int StringLength_14078F130(const char* pText)
{
    const __m128i* pBlock = (const __m128i*)((unsigned long long)pText & ~15ull);
    unsigned int nShift = (unsigned int)(unsigned long long)pText & 15;
    __m128i vZero = _mm_setzero_si128();
    unsigned int nMask = ((unsigned int)_mm_movemask_epi8(_mm_cmpeq_epi8(vZero, *pBlock)) >> nShift) << nShift;
    unsigned long nIndex;
    if (!_BitScanForward(&nIndex, nMask))
    {
        do
        {
            ++pBlock;
            nMask = _mm_movemask_epi8(_mm_cmpeq_epi8(vZero, *pBlock));
        } while (!nMask);
        unsigned long nLast;
        nIndex = !_BitScanForward(&nLast, nMask) ? 32 : nLast;
    }
    return (int)((unsigned int)(unsigned long long)pBlock - (unsigned int)(unsigned long long)pText) + nIndex;
}

// Holds a counted object.
struct Ref_14078F130
{
    Shared_00000001405A5060* pShared;       // 0x00

    __forceinline Ref_14078F130() : pShared(nullptr) {}
    __forceinline Ref_14078F130(const Ref_14078F130& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline Ref_14078F130(Ref_14078F130&& t) : pShared(t.pShared) { t.pShared = nullptr; }
    __forceinline ~Ref_14078F130()
    {
        Shared_00000001405A5060* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
    __forceinline Shared_00000001405A5060* operator->() const { return pShared; }
};

// A shared text.
struct Text_14078F130
{
    Ref_14078F130 tRef;                     // 0x00

    __forceinline const char* Data() const { return tRef.pShared ? tRef->Data() : nullptr; }
    __forceinline unsigned int Length() const { return tRef.pShared ? tRef->Length() : 0; }
    __forceinline bool IsEmpty() const
    {
        const char* sz = Data();
        return !sz || !*sz;
    }
    // The characters to write to, once no other text shares them.
    __forceinline char* Writable()
    {
        if (tRef.pShared == nullptr)
            return nullptr;
        sub_0000000140773EC0((Ref*)this);
        return (char*)tRef->Data();
    }
    __forceinline bool EndsWith(char c) const
    {
        const Shared_00000001405A5060* p = tRef.pShared;
        const unsigned int n = p ? p->nLength & 0x3FFFFFFF : 0;
        return p->Data()[n - 1] == c;
    }
    __forceinline void Append(const char* sz, unsigned int n)
    {
        if (*sz)
            sub_0000000140773F70((SharedRef_00000001405A5060*)this, sz, n);
    }
};

// Brings a path into its settled form.
__forceinline void Tidy(Text_14078F130& tPath)
{
    if (!tPath.IsEmpty())
    {
        sub_000000014077F0A0(tPath.Writable());
        sub_0000000140773B60((String_140773B60**)&tPath);
    }
}

// A folder's path ends in a slash.
__forceinline Text_14078F130 AsFolder(const Text_14078F130& tPath)
{
    Text_14078F130 tFolder = tPath;
    if (!tFolder.IsEmpty() && !tFolder.EndsWith('/'))
        tFolder.Append(g_0000000141631240, 1);
    return tFolder;
}

bool sub_00000001407A6230(const char* pText, const char* pPrefix, unsigned int nTextLength, unsigned int nPrefixLength);   // 0x00000001407A6230

// A folder that stands for a real one.
struct Mount_14078F130
{
    unsigned char pad00[0x18];
    Text_14078F130 tFolder;                 // 0x18
    Text_14078F130 tRealFolder;             // 0x20
};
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
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
struct Mounts_14078F130
{
    unsigned char pad00[0x28];
    Mount_14078F130** ppMounts;             // 0x28
    unsigned int nMounts;                   // 0x30
    unsigned char pad34[0x24];
    StringArray_14005CB50 tPaths;           // 0x58

    Text_14078F130 sub_000000014078F130(const Text_14078F130& tPath, SharedRef_00000001405A5060* pFound) const;
    Text_14078F130 sub_0000000140943370(const Text_14078F130& tPath, SharedRef_00000001405A5060* pFound) const;
};
__forceinline const char* Data_14078F130(const Shared_00000001405A5060* p)
{
    const char* pText;
    if (p)
    {
        pText = p->aText;
        if (p->nLength < 0)
            pText = *(const char* const*)pText;
    }
    else
        pText = nullptr;
    return pText;
}
__forceinline unsigned int Len_14078F130(const Shared_00000001405A5060* p) { return p ? p->nLength & 0x3FFFFFFF : 0; }
struct View_14078F130
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    __forceinline View_14078F130(const Text_14078F130& t)
    {
        nLength = Len_14078F130(t.tRef.pShared);
        pText = Data_14078F130(t.tRef.pShared);
    }
};
__forceinline bool StartsWith(View_14078F130 tText, View_14078F130 tPrefix)
{
    return sub_00000001407A6230(tText.pText, tPrefix.pText, tText.nLength, tPrefix.nLength);
}

// The real path of a path below one of the folders, the last one that fits, or an empty text; and the folder that it's below.
// 0x000000014078F130
__declspec(noinline) Text_14078F130 Mounts_14078F130::sub_000000014078F130(const Text_14078F130& tPath, SharedRef_00000001405A5060* pFound) const
{
    if (pFound)
        sub_00000001405AD780(pFound, nullptr);
    if (tPath.IsEmpty())
        return Text_14078F130();
    const Text_14078F130 tDir = AsFolder(tPath);
    for (unsigned int i = nMounts; i-- != 0;)
    {
        const Mount_14078F130* pMount = ppMounts[i];
        if (StartsWith(tDir, pMount->tFolder))
        {
            if (pFound)
                sub_00000001405AD780(pFound, (Shared_00000001405A5060*)ppMounts[i]);
            const Mount_14078F130* pHere = ppMounts[i];
            const char* pRest = tDir.Data() + pMount->tFolder.Length();
            Text_14078F130 tReal = pHere->tRealFolder;
            if (pRest && *pRest)
                sub_0000000140773F70((SharedRef_00000001405A5060*)&tReal, pRest, StringLength_14078F130(pRest));
            Tidy(tReal);
            return tReal;
        }
    }
    return Text_14078F130();
}
struct String_1407737E0;
String_1407737E0* sub_00000001407737E0(String_1407737E0* pString, const char* pText);   // 0x00000001407737E0
struct Raw_140943370
{
    Shared_00000001405A5060* p;             // 0x00

    __forceinline ~Raw_140943370()
    {
        if (p)
            p->Release();
    }
};
// A text from characters, or an empty one.
struct New_140943370
{
    Shared_00000001405A5060* p;             // 0x00

    __forceinline ~New_140943370()
    {
        if (p && (*(std::atomic<int>*)&p->nRefs)-- == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
    __forceinline operator const Text_14078F130&() const { return *(const Text_14078F130*)this; }
    __forceinline New_140943370(const char* sz) : p(nullptr)
    {
        if (sz && *sz)
        {
            Raw_140943370 tRaw;
            Take(*(Text_14078F130*)sub_00000001407737E0((String_1407737E0*)&tRaw, sz));
        }
    }
    __forceinline void Take(Text_14078F130& t)
    {
        Shared_00000001405A5060* pNew = t.tRef.pShared;
        p = pNew;
        t.tRef.pShared = nullptr;
        sub_00000001405AD780((SharedRef_00000001405A5060*)&t, nullptr);
    }
};
struct Rec_1405A5020;
unsigned int sub_00000001405A5020(Rec_1405A5020** ppRec);   // 0x00000001405A5020
void sub_0000000140B4C850(char* szOut, int nSize, const void* pPath);   // 0x0000000140B4C850
unsigned long long sub_0000000140B4CB40(char* szDest, unsigned long long nUnused, const char* szBase, const char* szTarget);   // 0x0000000140B4CB40

// Copies a text into a buffer of n bytes, always ending it.
static inline unsigned long long Copy_140943370(char* szTo, unsigned long long n, const char* szFrom)
{
    const unsigned long long nLength = strlen(szFrom);
    if (n)
    {
        const unsigned long long nCopy = nLength < n - 1 ? nLength : n - 1;
        memcpy(szTo, szFrom, nCopy);
        szTo[nCopy] = 0;
    }
    return nLength;
}
static inline bool IsSlash_140943370(char c) { return c == '/' || c == '\\'; }
// Tells whether a path begins at a root or a drive.
static inline bool IsWhole_140943370(const char* sz)
{
    return IsSlash_140943370(sz[0]) || (sz[0] && sz[1] == ':' && IsSlash_140943370(sz[2]));
}
// The characters of a text that is there.
__forceinline const char* Chars_140943370(const Shared_00000001405A5060* p) { return p->nLength < 0 ? *(const char* const*)p->aText : p->aText; }

// The real path of a path: a whole one is first taken from the first of the folders that it's below.
// 0x0000000140943370
Text_14078F130 Mounts_14078F130::sub_0000000140943370(const Text_14078F130& tPath, SharedRef_00000001405A5060* pFound) const
{
    if (tPath.Length() == 0)
        return tPath;
    if (IsWhole_140943370(Data_14078F130(tPath.tRef.pShared)))
    {
        char szRest[0x30C];
        char szWhole[0x30C];
        Copy_140943370(szRest, sizeof(szRest), Chars_140943370(tPath.tRef.pShared));
        sub_0000000140B4C850(szWhole, sizeof(szWhole), Chars_140943370(tPath.tRef.pShared));
        for (const String_000000014005D040 *p = tPaths.pData, *pEnd = p + tPaths.nSize; p != pEnd; ++p)
        {
            sub_0000000140B4CB40(szRest, sizeof(szRest), p->pData, szWhole);
            if (strlen(szRest) < sub_00000001405A5020((Rec_1405A5020**)&tPath))
                return sub_000000014078F130(New_140943370(szRest), pFound);
        }
    }
    return sub_000000014078F130(tPath, pFound);
}
