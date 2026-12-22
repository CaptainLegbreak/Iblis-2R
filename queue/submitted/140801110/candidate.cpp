// iblis: std:c++17
#include <atomic>
#include <emmintrin.h>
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
    // reloads in the original: 0x1408011B3 mov rax, [rsp+0x40] (the copied path, after the loop's calls) and 0x140801190 mov rax, [rbx+8] (the items, before each)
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
struct Ref_140801110
{
    Shared_0000000140614050* pShared;       // 0x00

    __forceinline Ref_140801110(const Ref_140801110& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_140801110()
    {
        Shared_0000000140614050* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
    __forceinline Shared_0000000140614050* operator->() const { return pShared; }
};

// A shared text.
struct Text_140801110
{
    Ref_140801110 tRef;                     // 0x00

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
    __forceinline bool Equals(const Text_140801110& t) const { return sub_00000001407E5650(*(const Text_1407E5650*)this, *(const Text_1407E5650*)&t); }
};

// Brings a path into its settled form.
__forceinline void Tidy(Text_140801110& tPath)
{
    if (!tPath.IsEmpty())
    {
        sub_00000001407F01C0(tPath.Writable());
        sub_00000001407E4C80((String_1407E4C80**)&tPath);
    }
}

// A counted object that goes by a path.
struct Item_140801110
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    Text_140801110 tPath;                   // 0x10

    __forceinline void AddRef() { ++*(std::atomic<int>*)&nRefs; }
};
struct ItemRef_140801110
{
    Item_140801110* pItem;                  // 0x00

    __forceinline ItemRef_140801110() : pItem(nullptr) {}
    __forceinline ItemRef_140801110(Item_140801110* pNew) : pItem(pNew)
    {
        if (pItem)
            pItem->AddRef();
    }
    __forceinline ItemRef_140801110(const ItemRef_140801110& t) : pItem(t.pItem)
    {
        if (pItem)
            pItem->AddRef();
    }
    ~ItemRef_140801110();
};
struct Owner_140801110
{
    char aPad00[8];
    ItemRef_140801110* pItems;              // 0x08
    unsigned int nItems;                    // 0x10

    ItemRef_140801110 sub_0000000140801110(const Text_140801110& tGiven);
};

// The item that goes by a path; the path is tidied first.
// 0x0000000140801110
ItemRef_140801110 Owner_140801110::sub_0000000140801110(const Text_140801110& tGiven)
{
    Text_140801110 tPath = tGiven;
    Tidy(tPath);
    for (unsigned int i = 0; i < nItems; ++i)
    {
        if (pItems[i].pItem->tPath.Equals(tPath))
            return pItems[i];
    }
    return nullptr;
}
