#include <atomic>
#include <emmintrin.h>
extern "C" unsigned char _BitScanReverse(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanReverse)
struct Place_14108E850 {};
inline void* operator new(unsigned long long, void* pWhere, Place_14108E850) noexcept { return pWhere; }
typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
extern int g_0000000141D38140;   // 0x0000000141D38140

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

// Compares n bytes, 16 at a time; pA is aligned.
inline bool EqualBytes_1407E5650(const char* pB, const char* pA, int n)
{
    if (pA == pB)
        return true;
    if (*pA != *pB)
        return false;
    const __m128i* pBlockA = (const __m128i*)pA;
    const __unaligned __m128i* pBlockB = (const __unaligned __m128i*)pB;
    while (n >= 16)
    {
        if (_mm_movemask_epi8(_mm_cmpeq_epi8(*pBlockA, *pBlockB)) != 0xFFFF)
            return false;
        n -= 16;
        ++pBlockA;
        ++pBlockB;
    }
    if (n == 0)
        return true;
    return ~(_mm_movemask_epi8(_mm_cmpeq_epi8(*pBlockA, *pBlockB)) | (0xFFFFFFFFu << n)) == 0;
}

// Tells whether two shared strings hold the same text; a missing one equals an empty one.
// 0x00000001407E5650
static __declspec(noinline) bool sub_00000001407E5650(const Text_1407E5650& tA, const Text_1407E5650& tB)
{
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
__declspec(noalias) unsigned int sub_00000001407E73C0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407E73C0
struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

// The length of a shared text, 0 for none.
__forceinline unsigned int Length_14108E850(const Text_1407E5650& t) { return t.pBlock ? t.pBlock->nFlags & 0x3FFFFFFF : 0; }
// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline const char* Data_14108E850(const Text_1407E5650& t)
{
    const char* pText = nullptr;
    if (t.pBlock)
    {
        pText = t.pBlock->aStorage;
        if ((int)t.pBlock->nFlags < 0)
            pText = *(const char* const*)pText;
    }
    return pText;
}
__forceinline unsigned int Hash_14108E850(const Text_1407E5650& t)
{
    const unsigned int nLength = Length_14108E850(t);
    const char* pText = Data_14108E850(t);
    return sub_00000001407E73C0(pText, nLength, nLength);
}

// A text and its value, negative for an empty place.
struct Entry_14108E850
{
    Text_1407E5650 tKey;                    // 0x00
    int nValue;                             // 0x08

    __forceinline Entry_14108E850(const Entry_14108E850& t)
    {
        const TextBlock_1407E5650* pBlock = t.tKey.pBlock;
        tKey.pBlock = pBlock;
        // The original counts with lock inc [rax+8].
        if (pBlock)
            ++*(std::atomic<int>*)&((Shared_0000000140614050*)pBlock)->nRefs;
        nValue = t.nValue;
    }
};
extern const Entry_14108E850 g_0000000141D38360;   // 0x0000000141D38360

struct Array_000000014108E6A0;
void sub_000000014108E6A0(Array_000000014108E6A0* pArray);   // 0x000000014108E6A0

__forceinline void* Allocate_14108E850(unsigned long long nSize)
{
    if (!nSize)
        return nullptr;
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, 16, 0);
    return sub_00000001407E2F70(nSize, 16, 0);
}
__forceinline unsigned int Log2_14108E850(unsigned int n)
{
    unsigned long nBit;
    if (!_BitScanReverse(&nBit, n))
        nBit = 0xFFFFFFFF;
    return nBit;
}

// Places for texts and values, found by the text's hash.
struct Table_14108E850
{
    Entry_14108E850* pData;                 // 0x00
    unsigned int nPlaces;                   // 0x08: a power of two
    unsigned int nCount;                    // 0x0C

    __forceinline Table_14108E850() : pData(nullptr), nPlaces(0), nCount(0) {}
    __forceinline ~Table_14108E850() { sub_000000014108E6A0((Array_000000014108E6A0*)this); }
    __forceinline bool Allocate(unsigned int nWanted)
    {
        if (nWanted <= nPlaces)
            return true;
        unsigned int n = nWanted;
        if (n & (n - 1))
            n = (unsigned int)(n + 1 != 0) << (Log2_14108E850(n) + 1);
        pData = (Entry_14108E850*)Allocate_14108E850((unsigned long long)n * 16);
        if (pData)
        {
            nPlaces = n;
            Entry_14108E850* p = pData;
            for (unsigned int i = 0; i < n; ++i, ++p)
                new (p, Place_14108E850()) Entry_14108E850(g_0000000141D38360);
        }
        return nPlaces >= nWanted;
    }
    __forceinline unsigned int Insert(const Entry_14108E850& t)
    {
        const unsigned int nMask = nPlaces - 1;
        unsigned int i = Hash_14108E850(t.tKey) & nMask;
        for (unsigned int nStep = 0; pData[i].nValue >= 0;)
        {
            if (sub_00000001407E5650(t.tKey, pData[i].tKey))
                return i;
            ++nStep;
            i = (i + nStep) & nMask;
        }
        Entry_14108E850* p = &pData[i];
        sub_000000014061D0E0((SharedRef_0000000140614050*)&p->tKey, (Shared_0000000140614050*)t.tKey.pBlock);
        p->nValue = t.nValue;
        ++nCount;
        return i;
    }

};

// Makes room for nWanted places, putting every entry in its place again. False when there is no memory.
// 0x000000014108E850
bool sub_000000014108E850(Table_14108E850* pTable, unsigned int nWanted)
{
    Table_14108E850 tNew;
    if (!tNew.Allocate(nWanted))
        return false;
    for (unsigned int i = 0; i < pTable->nPlaces; ++i)
    {
        const Entry_14108E850& t = pTable->pData[i];
        if (t.nValue >= 0)
        {
            if (tNew.Insert(t) == (unsigned int)g_0000000141D38140)
                return false;
        }
    }
    Entry_14108E850* pOld = pTable->pData;
    const unsigned int nOldPlaces = pTable->nPlaces;
    const unsigned int nOldCount = pTable->nCount;
    pTable->pData = tNew.pData;
    pTable->nPlaces = tNew.nPlaces;
    pTable->nCount = tNew.nCount;
    tNew.pData = pOld;
    tNew.nPlaces = nOldPlaces;
    tNew.nCount = nOldCount;
    return true;

}
