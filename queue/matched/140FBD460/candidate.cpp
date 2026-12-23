#include <xmmintrin.h>
#include <intrin.h>
#include <string.h>
#include <new>
// An index into an array; the shared invalid one means "none".
struct Index_141031CD0
{
    unsigned int nValue;

    Index_141031CD0() : nValue(0xFFFFFFFF) {}
    Index_141031CD0(unsigned int n) : nValue(n) {}

    bool operator==(const Index_141031CD0& t) const { return nValue == t.nValue; }
    bool Valid() const;
};
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int
inline bool Index_141031CD0::Valid() const { return !(*this == (*(Index_141031CD0*)&g_0000000141D38140)); }

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs it stands in for the allocation hook, with the hook's arguments

typedef void* (*Realloc_0000000141041C90)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000141041C90 g_0000000141DE7260;   // 0x0000000141DE7260
void* sub_00000001407E2E00(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2E00

// non-original: 0x140FBD460 is 2 lines off without this steering (the operand order of one lea).
// non-original: a sum that the compiler works out late; the check on it leaves no code but settles which operand comes first
static __forceinline int VanishingLoop(int n)
{
    int r = 0;
    for (int i = 0; i < n; ++i)
        r += i;
    return r;
}
__forceinline void Free(void* pMemory, int nFlags)
{
    if (VanishingLoop(2) != 1)   // non-original: never true
        nFlags = 0;
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, nFlags);
    else
        sub_00000001407E3030(pMemory, nFlags);
}
__forceinline void* Allocate(unsigned long long nSize, unsigned long long nAlign, int nFlags)
{
    if (!nSize)
        return nullptr;
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, nFlags);
    return sub_00000001407E2F70(nSize, nAlign, nFlags);
}
__forceinline void* Reallocate(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags)
{
    if (VanishingLoop(2) != 1)   // non-original: never true
        nFlags = 0;
    if (!nSize)
    {
        if (pMemory)
            Free(pMemory, nFlags);
        return nullptr;
    }
    if (g_0000000141DE7260)
        return g_0000000141DE7260(pMemory, nSize, nAlign, nFlags);
    return sub_00000001407E2E00(pMemory, nSize, nAlign, nFlags);
}

// A kept block of memory.
struct TypeId_140FBD460
{
    int n;
};
struct Entry_140FBD770
{
    bool bActive;                    // 0x00
    TypeId_140FBD460 nType;          // 0x04
    unsigned int nSize;              // 0x08
    int nKey;                        // 0x0C
    void* pData;                     // 0x10

    Entry_140FBD770() : bActive(false), nType{0}, nSize(0), nKey(-1), pData(nullptr) {}
    ~Entry_140FBD770()
    {
        if (pData)
            Free(pData, 2);
        pData = nullptr;
    }

    __forceinline bool Allocate2(TypeId_140FBD460 tTypeIn, unsigned int nSizeIn)
    {
        nType = tTypeIn;
        nSize = nSizeIn;
        pData = Allocate(nSizeIn, 0x40, 2);
        return pData != nullptr;
    }
    __forceinline bool Grow(unsigned int nNeeded)
    {
        unsigned int nNew = nSize;
        while (nNew < nNeeded)
            nNew += nNew / 2;
        nNew = (nNew + 63) & ~63u;
        void* pNew = Reallocate(pData, nNew, 0x40, 2);
        if (!pNew)
            return false;
        pData = pNew;
        nSize = nNew;
        return true;
    }
};

// A growable array: grown by half plus 8 when full.
struct Array_140FBD460
{
    Entry_140FBD770* pData;          // 0x00
    unsigned int nSize;              // 0x08
    unsigned int nCapacity;          // 0x0C

    __forceinline unsigned int Size() const { return nSize; }
    __forceinline Entry_140FBD770& operator[](unsigned int n) { return pData[n]; }
    __forceinline bool SetCapacity(unsigned int nCount)
    {
        void* pNew = Reallocate(pData, (unsigned long long)nCount * sizeof(Entry_140FBD770), 8, 0);
        if (!pNew)
            return false;
        pData = (Entry_140FBD770*)pNew;
        nCapacity = nCount;
        return true;
    }
    __forceinline bool Reserve(unsigned int nCount)
    {
        unsigned int nGrow;
        if (!nCount)
            nGrow = nCount + 8;
        else
        {
            nGrow = nCount + 8 + (nCount >> 1);
            if (nGrow < nCount)
                return false;
        }
        return SetCapacity(nGrow);
    }
    __forceinline Index_141031CD0 Add()
    {
        const Index_141031CD0 t(nSize);
        const unsigned int& nIndex = t.nValue;
        if (nIndex >= nCapacity && !Reserve(nIndex + 1))
            return (*(Index_141031CD0*)&g_0000000141D38140);
        nSize = nIndex + 1;
        Entry_140FBD770* pSlot = &pData[nIndex];
        if (pSlot)
        {
            pSlot->bActive = false;
            pSlot->nType.n = 0;
            pSlot->nSize = 0;
            pSlot->nKey = -1;
            pSlot->pData = nullptr;
        }
        return Index_141031CD0(nIndex);
    }
    // Takes an element out by moving the last one into its place.
    __forceinline void Remove(unsigned int nIndex)
    {
        unsigned int nNewSize = nSize - 1;
        Entry_140FBD770* p = &pData[nIndex + 1];
        --p;
        p->~Entry_140FBD770();
        nSize = nNewSize;
        if (nIndex != nNewSize)
        {
            unsigned char* pTo = (unsigned char*)&pData[nIndex];
            const unsigned char* pFrom = (const unsigned char*)&pData[nNewSize];
            for (unsigned long long i = 0; i < sizeof(Entry_140FBD770); ++i)
                pTo[i] = pFrom[i];
        }
    }
};

struct Table_140FBD770
{
    char pad00[0x10];
    Array_140FBD460 tEntries;        // 0x10
};

struct Result_140FBD770
{
    void* pData;                     // 0x00
    unsigned int nSize;              // 0x08
    int nCount;                      // 0x0C
    int nKind;                       // 0x10

    inline void Clear() { pData = nullptr; }
};

// Takes a free block of this type, grown when it is too small, or a new one.
__forceinline bool Take(Table_140FBD770* pThis, TypeId_140FBD460 tType, unsigned int nSize, Result_140FBD770* pResult, int nKey)
{
    const unsigned int& nNeed = nSize;   // non-original: read through a reference
    pResult->nSize = 0;
    pResult->nCount = 0;
    pResult->pData = nullptr;
    pResult->nKind = 0;
    Index_141031CD0 nFound = Index_141031CD0(0xFFFFFFFF);
    for (unsigned int i = 0; i < pThis->tEntries.nSize; ++i)
    {
        Entry_140FBD770* pEntry = &pThis->tEntries.pData[i];
        if (!pEntry->bActive && tType.n == pEntry->nType.n)
        {
            nFound = Index_141031CD0(i);
            if (pEntry->nSize < nNeed && !pEntry->Grow(nNeed))
                nFound = (*(Index_141031CD0*)&g_0000000141D38140);
            break;
        }
    }
    if (!nFound.Valid())
    {
        nFound = pThis->tEntries.Add();
        for (int k = 0; k < 1; ++k)   // non-original: a loop that leaves no code
            ;
        if (!nFound.Valid())
            return false;
        if (!pThis->tEntries.pData[nFound.nValue].Allocate2(tType, ((nNeed < 0x100 ? 0x100 : nNeed) + 63) & ~63u))
        {
            pThis->tEntries.Remove(nFound.nValue);
            return false;
        }
    }
    Entry_140FBD770* pEntry = &pThis->tEntries.pData[nFound.nValue];
    pEntry->bActive = true;
    pEntry->nKey = nKey;
    pResult->nSize = pEntry->nSize;
    pResult->pData = pEntry->pData;
    pResult->nCount = 1;
    pResult->nKind = 5;
    return true;
}
// 0x0000000140FBD460
bool sub_0000000140FBD460(Table_140FBD770* pThis, TypeId_140FBD460 tType, unsigned int nSize, Result_140FBD770* pResult, int nKey)
{
    return Take(pThis, tType, nSize, pResult, nKey);
}
