#include <atomic>
#include <emmintrin.h>
extern "C" unsigned char _BitScanReverse(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanReverse)
struct Place_14100A580 {};
inline void* operator new(unsigned long long, void* pWhere, Place_14100A580) noexcept { return pWhere; }
typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
extern int g_0000000141C48F60;   // 0x0000000141C48F60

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

// Compares n bytes, 16 at a time; pA is aligned.
inline bool EqualBytes_140774530(const char* pB, const char* pA, int n)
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
// 0x0000000140774530
static __declspec(noinline) bool sub_0000000140774530(const Text_140774530& tA, const Text_140774530& tB)
{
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
__declspec(noalias) unsigned int sub_00000001407762A0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407762A0
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

// The length of a shared text, 0 for none.
__forceinline unsigned int Length_14100A580(const Text_140774530& t) { return t.pBlock ? t.pBlock->nFlags & 0x3FFFFFFF : 0; }
// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline const char* Data_14100A580(const Text_140774530& t)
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
__forceinline unsigned int Hash_14100A580(const Text_140774530& t)
{
    const unsigned int nLength = Length_14100A580(t);
    const char* pText = Data_14100A580(t);
    return sub_00000001407762A0(pText, nLength, nLength);
}

// A text and its value, negative for an empty place.
struct Entry_14100A580
{
    Text_140774530 tKey;                    // 0x00
    int nValue;                             // 0x08

    __forceinline Entry_14100A580(const Entry_14100A580& t)
    {
        const TextBlock_140774530* pBlock = t.tKey.pBlock;
        tKey.pBlock = pBlock;
        // The original counts with lock inc [rax+8].
        if (pBlock)
            ++*(std::atomic<int>*)&((Shared_00000001405A5060*)pBlock)->nRefs;
        nValue = t.nValue;
    }
};
extern const Entry_14100A580 g_0000000141C49180;   // 0x0000000141C49180

struct Array_000000014100A3D0;
void sub_000000014100A3D0(Array_000000014100A3D0* pArray);   // 0x000000014100A3D0

__forceinline void* Allocate_14100A580(unsigned long long nSize)
{
    if (!nSize)
        return nullptr;
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, 16, 0);
    return sub_0000000140771E50(nSize, 16, 0);
}
__forceinline unsigned int Log2_14100A580(unsigned int n)
{
    unsigned long nBit;
    if (!_BitScanReverse(&nBit, n))
        nBit = 0xFFFFFFFF;
    return nBit;
}

// Places for texts and values, found by the text's hash.
struct Table_14100A580
{
    Entry_14100A580* pData;                 // 0x00
    unsigned int nPlaces;                   // 0x08: a power of two
    unsigned int nCount;                    // 0x0C

    __forceinline Table_14100A580() : pData(nullptr), nPlaces(0), nCount(0) {}
    __forceinline ~Table_14100A580() { sub_000000014100A3D0((Array_000000014100A3D0*)this); }
    __forceinline bool Allocate(unsigned int nWanted)
    {
        if (nWanted <= nPlaces)
            return true;
        unsigned int n = nWanted;
        if (n & (n - 1))
            n = (unsigned int)(n + 1 != 0) << (Log2_14100A580(n) + 1);
        pData = (Entry_14100A580*)Allocate_14100A580((unsigned long long)n * 16);
        if (pData)
        {
            nPlaces = n;
            Entry_14100A580* p = pData;
            for (unsigned int i = 0; i < n; ++i, ++p)
                new (p, Place_14100A580()) Entry_14100A580(g_0000000141C49180);
        }
        return nPlaces >= nWanted;
    }
    __forceinline unsigned int Insert(const Entry_14100A580& t)
    {
        const unsigned int nMask = nPlaces - 1;
        unsigned int i = Hash_14100A580(t.tKey) & nMask;
        for (unsigned int nStep = 0; pData[i].nValue >= 0;)
        {
            if (sub_0000000140774530(t.tKey, pData[i].tKey))
                return i;
            ++nStep;
            i = (i + nStep) & nMask;
        }
        Entry_14100A580* p = &pData[i];
        sub_00000001405AD780((SharedRef_00000001405A5060*)&p->tKey, (Shared_00000001405A5060*)t.tKey.pBlock);
        p->nValue = t.nValue;
        ++nCount;
        return i;
    }

};

// Makes room for nWanted places, putting every entry in its place again. False when there is no memory.
// 0x000000014100A580
bool sub_000000014100A580(Table_14100A580* pTable, unsigned int nWanted)
{
    Table_14100A580 tNew;
    if (!tNew.Allocate(nWanted))
        return false;
    for (unsigned int i = 0; i < pTable->nPlaces; ++i)
    {
        const Entry_14100A580& t = pTable->pData[i];
        if (t.nValue >= 0)
        {
            if (tNew.Insert(t) == (unsigned int)g_0000000141C48F60)
                return false;
        }
    }
    Entry_14100A580* pOld = pTable->pData;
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
