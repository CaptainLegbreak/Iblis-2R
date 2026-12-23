// iblis: std:c++17
#include <atomic>
#include <string.h>
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// The characters of a shared text, after their count and length. The count is a std::atomic<int>: the original changes it
// with lock inc [p+8] and lock xadd [p+8].
struct Shared_0000000140614050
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
            if (g_0000000141DE7278)
                g_0000000141DE7278(this, 0);
            else
                sub_00000001407E3030(this, 0);
        }
    }
};
struct Ref;
__declspec(noalias) void sub_00000001407E4FE0(Ref* pString);   // 0x00000001407E4FE0
void sub_00000001407F01C0(const char* sz);   // 0x00000001407F01C0
struct String_1407E4C80;
__declspec(noalias) void sub_00000001407E4C80(String_1407E4C80** pString);   // 0x00000001407E4C80
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0
// The slash that ends a folder's path.
extern const char g_000000014171D2C4[2];   // 0x000000014171D2C4
__declspec(noalias) void sub_00000001407E5090(SharedRef_0000000140614050* pRef, const char* pText, unsigned int nLength);   // 0x00000001407E5090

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
static inline int StringLength_140800250(const char* pText)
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
struct Ref_140800250
{
    Shared_0000000140614050* pShared;       // 0x00

    __forceinline Ref_140800250() : pShared(nullptr) {}
    __forceinline Ref_140800250(const Ref_140800250& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline Ref_140800250(Ref_140800250&& t) : pShared(t.pShared) { t.pShared = nullptr; }
    __forceinline ~Ref_140800250()
    {
        Shared_0000000140614050* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
    __forceinline Shared_0000000140614050* operator->() const { return pShared; }
};

// A shared text.
struct Text_140800250
{
    Ref_140800250 tRef;                     // 0x00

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
        sub_00000001407E4FE0((Ref*)this);
        return (char*)tRef->Data();
    }
    __forceinline bool EndsWith(char c) const
    {
        const Shared_0000000140614050* p = tRef.pShared;
        const unsigned int n = p ? p->nLength & 0x3FFFFFFF : 0;
        return p->Data()[n - 1] == c;
    }
    __forceinline void Append(const char* sz, unsigned int n)
    {
        if (*sz)
            sub_00000001407E5090((SharedRef_0000000140614050*)this, sz, n);
    }
};

// Brings a path into its settled form.
__forceinline void Tidy(Text_140800250& tPath)
{
    if (!tPath.IsEmpty())
    {
        sub_00000001407F01C0(tPath.Writable());
        sub_00000001407E4C80((String_1407E4C80**)&tPath);
    }
}

// A folder's path ends in a slash.
__forceinline Text_140800250 AsFolder(const Text_140800250& tPath)
{
    Text_140800250 tFolder = tPath;
    if (!tFolder.IsEmpty() && !tFolder.EndsWith('/'))
        tFolder.Append(g_000000014171D2C4, 1);
    return tFolder;
}

bool sub_0000000140817350(const char* pText, const char* pPrefix, unsigned int nTextLength, unsigned int nPrefixLength);   // 0x0000000140817350

// A folder that stands for a real one.
struct Mount_140800250
{
    unsigned char pad00[0x18];
    Text_140800250 tFolder;                 // 0x18
    Text_140800250 tRealFolder;             // 0x20
};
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
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
struct Mounts_140800250
{
    unsigned char pad00[0x28];
    Mount_140800250** ppMounts;             // 0x28
    unsigned int nMounts;                   // 0x30
    unsigned char pad34[0x24];
    StringArray_14005CB40 tPaths;           // 0x58

    Text_140800250 sub_0000000140800250(const Text_140800250& tPath, SharedRef_0000000140614050* pFound) const;
    Text_140800250 sub_00000001409B5FC0(const Text_140800250& tPath, SharedRef_0000000140614050* pFound) const;
};
__forceinline const char* Data_140800250(const Shared_0000000140614050* p)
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
__forceinline unsigned int Len_140800250(const Shared_0000000140614050* p) { return p ? p->nLength & 0x3FFFFFFF : 0; }
struct View_140800250
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    __forceinline View_140800250(const Text_140800250& t)
    {
        nLength = Len_140800250(t.tRef.pShared);
        pText = Data_140800250(t.tRef.pShared);
    }
};
__forceinline bool StartsWith(View_140800250 tText, View_140800250 tPrefix)
{
    return sub_0000000140817350(tText.pText, tPrefix.pText, tText.nLength, tPrefix.nLength);
}

// The real path of a path below one of the folders, the last one that fits, or an empty text; and the folder that it's below.
// 0x0000000140800250
__declspec(noinline) Text_140800250 Mounts_140800250::sub_0000000140800250(const Text_140800250& tPath, SharedRef_0000000140614050* pFound) const
{
    if (pFound)
        sub_000000014061D0E0(pFound, nullptr);
    if (tPath.IsEmpty())
        return Text_140800250();
    const Text_140800250 tDir = AsFolder(tPath);
    for (unsigned int i = nMounts; i-- != 0;)
    {
        const Mount_140800250* pMount = ppMounts[i];
        if (StartsWith(tDir, pMount->tFolder))
        {
            if (pFound)
                sub_000000014061D0E0(pFound, (Shared_0000000140614050*)ppMounts[i]);
            const Mount_140800250* pHere = ppMounts[i];
            const char* pRest = tDir.Data() + pMount->tFolder.Length();
            Text_140800250 tReal = pHere->tRealFolder;
            if (pRest && *pRest)
                sub_00000001407E5090((SharedRef_0000000140614050*)&tReal, pRest, StringLength_140800250(pRest));
            Tidy(tReal);
            return tReal;
        }
    }
    return Text_140800250();
}
struct String_1407E4900;
String_1407E4900* sub_00000001407E4900(String_1407E4900* pString, const char* pText);   // 0x00000001407E4900
struct Raw_1409B5FC0
{
    Shared_0000000140614050* p;             // 0x00

    __forceinline ~Raw_1409B5FC0()
    {
        if (p)
            p->Release();
    }
};
// A text from characters, or an empty one.
struct New_1409B5FC0
{
    Shared_0000000140614050* p;             // 0x00

    __forceinline ~New_1409B5FC0()
    {
        if (p && (*(std::atomic<int>*)&p->nRefs)-- == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
    __forceinline operator const Text_140800250&() const { return *(const Text_140800250*)this; }
    __forceinline New_1409B5FC0(const char* sz) : p(nullptr)
    {
        if (sz && *sz)
        {
            Raw_1409B5FC0 tRaw;
            Take(*(Text_140800250*)sub_00000001407E4900((String_1407E4900*)&tRaw, sz));
        }
    }
    __forceinline void Take(Text_140800250& t)
    {
        Shared_0000000140614050* pNew = t.tRef.pShared;
        p = pNew;
        t.tRef.pShared = nullptr;
        sub_000000014061D0E0((SharedRef_0000000140614050*)&t, nullptr);
    }
};
struct Rec_140614010;
unsigned int sub_0000000140614010(Rec_140614010** ppRec);   // 0x0000000140614010
void sub_0000000140BC6CC0(char* szOut, int nSize, const void* pPath);   // 0x0000000140BC6CC0
unsigned long long sub_0000000140BC6FB0(char* szDest, unsigned long long nUnused, const char* szBase, const char* szTarget);   // 0x0000000140BC6FB0

// Copies a text into a buffer of n bytes, always ending it.
static inline unsigned long long Copy_1409B5FC0(char* szTo, unsigned long long n, const char* szFrom)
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
static inline bool IsSlash_1409B5FC0(char c) { return c == '/' || c == '\\'; }
// Tells whether a path begins at a root or a drive.
static inline bool IsWhole_1409B5FC0(const char* sz)
{
    return IsSlash_1409B5FC0(sz[0]) || (sz[0] && sz[1] == ':' && IsSlash_1409B5FC0(sz[2]));
}
// The characters of a text that is there.
__forceinline const char* Chars_1409B5FC0(const Shared_0000000140614050* p) { return p->nLength < 0 ? *(const char* const*)p->aText : p->aText; }

// The real path of a path: a whole one is first taken from the first of the folders that it's below.
// 0x00000001409B5FC0
Text_140800250 Mounts_140800250::sub_00000001409B5FC0(const Text_140800250& tPath, SharedRef_0000000140614050* pFound) const
{
    if (tPath.Length() == 0)
        return tPath;
    if (IsWhole_1409B5FC0(Data_140800250(tPath.tRef.pShared)))
    {
        char szRest[0x30C];
        char szWhole[0x30C];
        Copy_1409B5FC0(szRest, sizeof(szRest), Chars_1409B5FC0(tPath.tRef.pShared));
        sub_0000000140BC6CC0(szWhole, sizeof(szWhole), Chars_1409B5FC0(tPath.tRef.pShared));
        for (const String_000000014005D060 *p = tPaths.pData, *pEnd = p + tPaths.nSize; p != pEnd; ++p)
        {
            sub_0000000140BC6FB0(szRest, sizeof(szRest), p->pData, szWhole);
            if (strlen(szRest) < sub_0000000140614010((Rec_140614010**)&tPath))
                return sub_0000000140800250(New_1409B5FC0(szRest), pFound);
        }
    }
    return sub_0000000140800250(tPath, pFound);
}
