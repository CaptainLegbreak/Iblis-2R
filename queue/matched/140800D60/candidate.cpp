// iblis: std:c++17
#include <atomic>
#include <emmintrin.h>
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called, without the retry function, since it stands in for the hook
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

// A shared string's block: flags with the length, then the text in place, or a pointer to it when the top flag is set.
struct TextBlock_1407E5650
{
    unsigned char aHeader[16];                // 0x00
    unsigned int nFlags;                      // 0x10, length in the low 30 bits
    unsigned char pad14[12];
    union                                     // 0x20
    {
        const char* pExternal;
        char aStorage[16];
    };

    int GetLength() const { return nFlags & 0x3FFFFFFF; }
    const char* GetData() const
    {
        const char* pText = aStorage;
        if (nFlags & 0x80000000)
            pText = pExternal;
        return pText;
    }
};

struct Text_1407E5650
{
    const TextBlock_1407E5650* pBlock;
};

// Compares n bytes, 16 at a time; both are aligned.
inline bool EqualBytes_1407E5650(const char* pB, const char* pA, int n)
{
    if (pA == pB)
        return true;
    if (*pA != *pB)
        return false;
    const __m128i* pBlockA = (const __m128i*)pA;
    const __m128i* pBlockB = (const __m128i*)pB;
    while (n >= 16)
    {
        if (_mm_movemask_epi8(_mm_cmpeq_epi8(_mm_load_si128(pBlockA), _mm_load_si128(pBlockB))) != 0xFFFF)
            return false;
        n -= 16;
        ++pBlockA;
        ++pBlockB;
    }
    if (n == 0)
        return true;
    return ~(_mm_movemask_epi8(_mm_cmpeq_epi8(_mm_load_si128(pBlockA), _mm_load_si128(pBlockB))) | (0xFFFFFFFFu << n)) == 0;
}

// Tells whether two shared strings hold the same text; a missing one equals an empty one.
// 0x00000001407E5650
static __declspec(noinline) bool sub_00000001407E5650(const Text_1407E5650& tA, const Text_1407E5650& tB)
{
    // non-original: each text is stored back to itself, which leaves no code; the original's callers read their texts again after this call
    // reloads in the original: 0x140800EC2 mov rbx, [rsp+0x60] (the copied folder, after the loop's calls) and 0x140800E70 mov rax, [rsi+8] (the items, before each)
    const_cast<Text_1407E5650&>(tA).pBlock = tA.pBlock;
    const_cast<Text_1407E5650&>(tB).pBlock = tB.pBlock;
    const TextBlock_1407E5650* pA = tA.pBlock;
    const TextBlock_1407E5650* pB = tB.pBlock;
    if ((bool)((pA != nullptr) & (pB != nullptr)))
    {
        const char* pTextA = pA->GetData();
        const char* pTextB = pB->GetData();
        if (pA->GetLength() != pB->GetLength())
            return false;
        return EqualBytes_1407E5650(pTextB, pTextA, pA->GetLength());
    }
    if (pA != nullptr)
        return *pA->GetData() == 0;
    if (pB != nullptr)
        return *pB->GetData() == 0;
    return true;
}

// Holds a counted object.
struct Ref_140800D60
{
    Shared_0000000140614050* pShared;       // 0x00

    __forceinline Ref_140800D60() : pShared(nullptr) {}
    __forceinline Ref_140800D60(const Ref_140800D60& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_140800D60()
    {
        Shared_0000000140614050* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
    __forceinline Shared_0000000140614050* operator->() const { return pShared; }
};

// A shared text.
struct Text_140800D60
{
    Ref_140800D60 tRef;                     // 0x00

    __forceinline const char* Data() const { return tRef.pShared ? tRef->Data() : nullptr; }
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
    __forceinline bool Equals(const Text_140800D60& t) const { return sub_00000001407E5650(*(const Text_1407E5650*)this, *(const Text_1407E5650*)&t); }
};

// Brings a path into its settled form.
__forceinline void Tidy(Text_140800D60& tPath)
{
    if (!tPath.IsEmpty())
    {
        sub_00000001407F01C0(tPath.Writable());
        sub_00000001407E4C80((String_1407E4C80**)&tPath);
    }
}

// A folder's path ends in a slash.
__forceinline Text_140800D60 AsFolder(const Text_140800D60& tPath)
{
    Text_140800D60 tFolder = tPath;
    if (!tFolder.IsEmpty() && !tFolder.EndsWith('/'))
        tFolder.Append(g_000000014171D2C4, 1);
    return tFolder;
}

struct Pack_140800D60
{
    void* pVftable;                         // 0x00
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    Text_140800D60 tPath;                   // 0x10
    Text_140800D60 tFolder;                 // 0x18
    Text_140800D60 tRealFolder;             // 0x20
    int n28;                                // 0x28
    bool b2C;                               // 0x2C

    __declspec(noalias) Pack_140800D60(const Text_140800D60& tNewPath, const Text_140800D60& tNewRealPath, bool bNew2C);   // 0x0000000140801FD0
};
struct PackRef_140800D60
{
    Pack_140800D60* pPack;                  // 0x00

    __forceinline PackRef_140800D60() : pPack(nullptr) {}
    __forceinline PackRef_140800D60(const PackRef_140800D60& t) : pPack(t.pPack)
    {
        if (pPack)
            ++*(std::atomic<int>*)&pPack->nRefs;
    }
    ~PackRef_140800D60();
    __forceinline PackRef_140800D60& operator=(Pack_140800D60* pNew)
    {
        sub_000000014061D0E0((SharedRef_0000000140614050*)this, (Shared_0000000140614050*)pNew);
        return *this;
    }
};
struct Array_1407FC2B0;
bool sub_00000001407FC2B0(Array_1407FC2B0* pArray, unsigned int nNewCapacity);   // 0x00000001407FC2B0

// Makes an object in memory that may be missing: nothing is made then.
struct Place_140800D60 {};
inline void* operator new(unsigned long long, void* pWhere, Place_140800D60) noexcept { return pWhere; }
struct PackArray_140800D60
{
    PackRef_140800D60* pData;               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline bool Add(const PackRef_140800D60& t)
    {
        const unsigned int nOld = nCount;
        const unsigned int nNew = nOld + 1;
        if (nOld >= nCapacity && !sub_00000001407FC2B0((Array_1407FC2B0*)this, nNew))
            return false;
        nCount = nNew;
        new (&pData[nOld], Place_140800D60()) PackRef_140800D60(t);
        return true;
    }
};
struct Dispatcher_1408017A0;
void sub_00000001408017A0(Dispatcher_1408017A0* pThis, void* pArg, int nArg);   // 0x00000001408017A0
struct Files_140800D60
{
    void* pVftable;                         // 0x00
    PackArray_140800D60 tPacks;             // 0x08

    PackRef_140800D60 sub_0000000140800D60(const Text_140800D60& tGiven, const Text_140800D60& tGivenReal, bool b);
};

// The set of files that goes by a path and a real folder; adds one when there is none yet, and tells the listeners.
// 0x0000000140800D60
PackRef_140800D60 Files_140800D60::sub_0000000140800D60(const Text_140800D60& tGiven, const Text_140800D60& tGivenReal, bool b)
{
    Text_140800D60 tPath = tGiven;
    Tidy(tPath);
    const Text_140800D60 tReal = AsFolder(tGivenReal);
    PackRef_140800D60 tFound;
    for (unsigned int i = 0; i < tPacks.nCount; ++i)
    {
        if (tPacks.pData[i].pPack->tPath.Equals(tPath) && tPacks.pData[i].pPack->tRealFolder.Equals(tReal))
        {
            tFound = tPacks.pData[i].pPack;
            break;
        }
    }
    if (!tFound.pPack)
    {
        void* p = g_0000000141DE7268 ? g_0000000141DE7268(sizeof(Pack_140800D60), 8, 0) : sub_00000001407E2F70(sizeof(Pack_140800D60), 8, 0);
        tFound = new (p, Place_140800D60()) Pack_140800D60(tPath, tGivenReal, b);
        if (tFound.pPack)
        {
            tPacks.Add(tFound);
            sub_00000001408017A0((Dispatcher_1408017A0*)this, tFound.pPack, 0);
        }
    }
    return tFound;
}
