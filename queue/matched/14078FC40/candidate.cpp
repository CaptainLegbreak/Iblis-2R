// iblis: std:c++17
#include <atomic>
#include <emmintrin.h>
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called, without the retry function, since it stands in for the hook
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

// A shared string's block: flags with the length, then the text in place, or a pointer to it when the top flag is set.
struct TextBlock_140774530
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

struct Text_140774530
{
    const TextBlock_140774530* pBlock;
};

// Compares n bytes, 16 at a time; both are aligned.
inline bool EqualBytes_140774530(const char* pB, const char* pA, int n)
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
// 0x0000000140774530
static __declspec(noinline) bool sub_0000000140774530(const Text_140774530& tA, const Text_140774530& tB)
{
    // non-original: each text is stored back to itself, which leaves no code; the original's callers read their texts again after this call
    // reloads in the original: 0x140800EC2 mov rbx, [rsp+0x60] (the copied folder, after the loop's calls) and 0x140800E70 mov rax, [rsi+8] (the items, before each)
    const_cast<Text_140774530&>(tA).pBlock = tA.pBlock;
    const_cast<Text_140774530&>(tB).pBlock = tB.pBlock;
    const TextBlock_140774530* pA = tA.pBlock;
    const TextBlock_140774530* pB = tB.pBlock;
    if ((bool)((pA != nullptr) & (pB != nullptr)))
    {
        const char* pTextA = pA->GetData();
        const char* pTextB = pB->GetData();
        if (pA->GetLength() != pB->GetLength())
            return false;
        return EqualBytes_140774530(pTextB, pTextA, pA->GetLength());
    }
    if (pA != nullptr)
        return *pA->GetData() == 0;
    if (pB != nullptr)
        return *pB->GetData() == 0;
    return true;
}

// Holds a counted object.
struct Ref_14078FC40
{
    Shared_00000001405A5060* pShared;       // 0x00

    __forceinline Ref_14078FC40() : pShared(nullptr) {}
    __forceinline Ref_14078FC40(const Ref_14078FC40& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_14078FC40()
    {
        Shared_00000001405A5060* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
    __forceinline Shared_00000001405A5060* operator->() const { return pShared; }
};

// A shared text.
struct Text_14078FC40
{
    Ref_14078FC40 tRef;                     // 0x00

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
    __forceinline bool Equals(const Text_14078FC40& t) const { return sub_0000000140774530(*(const Text_140774530*)this, *(const Text_140774530*)&t); }
};

// Brings a path into its settled form.
__forceinline void Tidy(Text_14078FC40& tPath)
{
    if (!tPath.IsEmpty())
    {
        sub_000000014077F0A0(tPath.Writable());
        sub_0000000140773B60((String_140773B60**)&tPath);
    }
}

// A folder's path ends in a slash.
__forceinline Text_14078FC40 AsFolder(const Text_14078FC40& tPath)
{
    Text_14078FC40 tFolder = tPath;
    if (!tFolder.IsEmpty() && !tFolder.EndsWith('/'))
        tFolder.Append(g_0000000141631240, 1);
    return tFolder;
}

struct Pack_14078FC40
{
    void* pVftable;                         // 0x00
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    Text_14078FC40 tPath;                   // 0x10
    Text_14078FC40 tFolder;                 // 0x18
    Text_14078FC40 tRealFolder;             // 0x20
    int n28;                                // 0x28
    bool b2C;                               // 0x2C

    __declspec(noalias) Pack_14078FC40(const Text_14078FC40& tNewPath, const Text_14078FC40& tNewRealPath, bool bNew2C);   // 0x0000000140790EB0
};
struct PackRef_14078FC40
{
    Pack_14078FC40* pPack;                  // 0x00

    __forceinline PackRef_14078FC40() : pPack(nullptr) {}
    __forceinline PackRef_14078FC40(const PackRef_14078FC40& t) : pPack(t.pPack)
    {
        if (pPack)
            ++*(std::atomic<int>*)&pPack->nRefs;
    }
    ~PackRef_14078FC40();
    __forceinline PackRef_14078FC40& operator=(Pack_14078FC40* pNew)
    {
        sub_00000001405AD780((SharedRef_00000001405A5060*)this, (Shared_00000001405A5060*)pNew);
        return *this;
    }
};
struct Array_14078B190;
bool sub_000000014078B190(Array_14078B190* pArray, unsigned int nNewCapacity);   // 0x000000014078B190

// Makes an object in memory that may be missing: nothing is made then.
struct Place_14078FC40 {};
inline void* operator new(unsigned long long, void* pWhere, Place_14078FC40) noexcept { return pWhere; }
struct PackArray_14078FC40
{
    PackRef_14078FC40* pData;               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline bool Add(const PackRef_14078FC40& t)
    {
        const unsigned int nOld = nCount;
        const unsigned int nNew = nOld + 1;
        if (nOld >= nCapacity && !sub_000000014078B190((Array_14078B190*)this, nNew))
            return false;
        nCount = nNew;
        new (&pData[nOld], Place_14078FC40()) PackRef_14078FC40(t);
        return true;
    }
};
struct Dispatcher_140790680;
void sub_0000000140790680(Dispatcher_140790680* pThis, void* pArg, int nArg);   // 0x0000000140790680
struct Files_14078FC40
{
    void* pVftable;                         // 0x00
    PackArray_14078FC40 tPacks;             // 0x08

    PackRef_14078FC40 sub_000000014078FC40(const Text_14078FC40& tGiven, const Text_14078FC40& tGivenReal, bool b);
};

// The set of files that goes by a path and a real folder; adds one when there is none yet, and tells the listeners.
// 0x000000014078FC40
PackRef_14078FC40 Files_14078FC40::sub_000000014078FC40(const Text_14078FC40& tGiven, const Text_14078FC40& tGivenReal, bool b)
{
    Text_14078FC40 tPath = tGiven;
    Tidy(tPath);
    const Text_14078FC40 tReal = AsFolder(tGivenReal);
    PackRef_14078FC40 tFound;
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
        void* p = g_0000000141CF8060 ? g_0000000141CF8060(sizeof(Pack_14078FC40), 8, 0) : sub_0000000140771E50(sizeof(Pack_14078FC40), 8, 0);
        tFound = new (p, Place_14078FC40()) Pack_14078FC40(tPath, tGivenReal, b);
        if (tFound.pPack)
        {
            tPacks.Add(tFound);
            sub_0000000140790680((Dispatcher_140790680*)this, tFound.pPack, 0);
        }
    }
    return tFound;
}
