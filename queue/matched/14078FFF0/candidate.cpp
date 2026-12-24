// iblis: std:c++17
#include <atomic>
#include <emmintrin.h>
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
    // reloads in the original: 0x1408011B3 mov rax, [rsp+0x40] (the copied path, after the loop's calls) and 0x140801190 mov rax, [rbx+8] (the items, before each)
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
struct Ref_14078FFF0
{
    Shared_00000001405A5060* pShared;       // 0x00

    __forceinline Ref_14078FFF0(const Ref_14078FFF0& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_14078FFF0()
    {
        Shared_00000001405A5060* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
    __forceinline Shared_00000001405A5060* operator->() const { return pShared; }
};

// A shared text.
struct Text_14078FFF0
{
    Ref_14078FFF0 tRef;                     // 0x00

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
    __forceinline bool Equals(const Text_14078FFF0& t) const { return sub_0000000140774530(*(const Text_140774530*)this, *(const Text_140774530*)&t); }
};

// Brings a path into its settled form.
__forceinline void Tidy(Text_14078FFF0& tPath)
{
    if (!tPath.IsEmpty())
    {
        sub_000000014077F0A0(tPath.Writable());
        sub_0000000140773B60((String_140773B60**)&tPath);
    }
}

// A counted object that goes by a path.
struct Item_14078FFF0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    Text_14078FFF0 tPath;                   // 0x10

    __forceinline void AddRef() { ++*(std::atomic<int>*)&nRefs; }
};
struct ItemRef_14078FFF0
{
    Item_14078FFF0* pItem;                  // 0x00

    __forceinline ItemRef_14078FFF0() : pItem(nullptr) {}
    __forceinline ItemRef_14078FFF0(Item_14078FFF0* pNew) : pItem(pNew)
    {
        if (pItem)
            pItem->AddRef();
    }
    __forceinline ItemRef_14078FFF0(const ItemRef_14078FFF0& t) : pItem(t.pItem)
    {
        if (pItem)
            pItem->AddRef();
    }
    ~ItemRef_14078FFF0();
};
struct Owner_14078FFF0
{
    char aPad00[8];
    ItemRef_14078FFF0* pItems;              // 0x08
    unsigned int nItems;                    // 0x10

    ItemRef_14078FFF0 sub_000000014078FFF0(const Text_14078FFF0& tGiven);
};

// The item that goes by a path; the path is tidied first.
// 0x000000014078FFF0
ItemRef_14078FFF0 Owner_14078FFF0::sub_000000014078FFF0(const Text_14078FFF0& tGiven)
{
    Text_14078FFF0 tPath = tGiven;
    Tidy(tPath);
    for (unsigned int i = 0; i < nItems; ++i)
    {
        if (pItems[i].pItem->tPath.Equals(tPath))
            return pItems[i];
    }
    return nullptr;
}
