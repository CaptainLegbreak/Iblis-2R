#include <xmmintrin.h>
#include <intrin.h>
#include <string.h>
#include <new>
// An index into an array; the shared invalid one means "none".
struct Index_140FADA00
{
    unsigned int nValue;

    Index_140FADA00() : nValue(0xFFFFFFFF) {}
    Index_140FADA00(unsigned int n) : nValue(n) {}

    bool operator==(const Index_140FADA00& t) const { return nValue == t.nValue; }
    bool Valid() const;
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60
inline bool Index_140FADA00::Valid() const { return !(*this == (*(Index_140FADA00*)&g_0000000141C48F60)); }

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs it stands in for the allocation hook, with the hook's arguments

typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0

// non-original: 0x140F39190 is 2 lines off without this steering (the operand order of one lea).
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
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, nFlags);
    else
        sub_0000000140771F10(pMemory, nFlags);
}
__forceinline void* Allocate(unsigned long long nSize, unsigned long long nAlign, int nFlags)
{
    if (!nSize)
        return nullptr;
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, nFlags);
    return sub_0000000140771E50(nSize, nAlign, nFlags);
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
    if (g_0000000141CF8050)
        return g_0000000141CF8050(pMemory, nSize, nAlign, nFlags);
    return sub_0000000140771CE0(pMemory, nSize, nAlign, nFlags);
}

// A kept block of memory.
struct TypeId_140F39190
{
    int n;
};
struct Entry_140F394A0
{
    bool bActive;                    // 0x00
    TypeId_140F39190 nType;          // 0x04
    unsigned int nSize;              // 0x08
    int nKey;                        // 0x0C
    void* pData;                     // 0x10

    Entry_140F394A0() : bActive(false), nType{0}, nSize(0), nKey(-1), pData(nullptr) {}
    ~Entry_140F394A0()
    {
        if (pData)
            Free(pData, 2);
        pData = nullptr;
    }

    __forceinline bool Allocate2(TypeId_140F39190 tTypeIn, unsigned int nSizeIn)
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
struct Array_140F39190
{
    Entry_140F394A0* pData;          // 0x00
    unsigned int nSize;              // 0x08
    unsigned int nCapacity;          // 0x0C

    __forceinline unsigned int Size() const { return nSize; }
    __forceinline Entry_140F394A0& operator[](unsigned int n) { return pData[n]; }
    __forceinline bool SetCapacity(unsigned int nCount)
    {
        void* pNew = Reallocate(pData, (unsigned long long)nCount * sizeof(Entry_140F394A0), 8, 0);
        if (!pNew)
            return false;
        pData = (Entry_140F394A0*)pNew;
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
    __forceinline Index_140FADA00 Add()
    {
        const Index_140FADA00 t(nSize);
        const unsigned int& nIndex = t.nValue;
        if (nIndex >= nCapacity && !Reserve(nIndex + 1))
            return (*(Index_140FADA00*)&g_0000000141C48F60);
        nSize = nIndex + 1;
        Entry_140F394A0* pSlot = &pData[nIndex];
        if (pSlot)
        {
            pSlot->bActive = false;
            pSlot->nType.n = 0;
            pSlot->nSize = 0;
            pSlot->nKey = -1;
            pSlot->pData = nullptr;
        }
        return Index_140FADA00(nIndex);
    }
    // Takes an element out by moving the last one into its place.
    __forceinline void Remove(unsigned int nIndex)
    {
        unsigned int nNewSize = nSize - 1;
        Entry_140F394A0* p = &pData[nIndex + 1];
        --p;
        p->~Entry_140F394A0();
        nSize = nNewSize;
        if (nIndex != nNewSize)
        {
            unsigned char* pTo = (unsigned char*)&pData[nIndex];
            const unsigned char* pFrom = (const unsigned char*)&pData[nNewSize];
            for (unsigned long long i = 0; i < sizeof(Entry_140F394A0); ++i)
                pTo[i] = pFrom[i];
        }
    }
};

struct Table_140F394A0
{
    char pad00[0x10];
    Array_140F39190 tEntries;        // 0x10
};

struct Result_140F394A0
{
    void* pData;                     // 0x00
    unsigned int nSize;              // 0x08
    int nCount;                      // 0x0C
    int nKind;                       // 0x10

    inline void Clear() { pData = nullptr; }
};

// Takes a free block of this type, grown when it is too small, or a new one.
__forceinline bool Take(Table_140F394A0* pThis, TypeId_140F39190 tType, unsigned int nSize, Result_140F394A0* pResult, int nKey)
{
    const unsigned int& nNeed = nSize;   // non-original: read through a reference
    pResult->nSize = 0;
    pResult->nCount = 0;
    pResult->pData = nullptr;
    pResult->nKind = 0;
    Index_140FADA00 nFound = Index_140FADA00(0xFFFFFFFF);
    for (unsigned int i = 0; i < pThis->tEntries.nSize; ++i)
    {
        Entry_140F394A0* pEntry = &pThis->tEntries.pData[i];
        if (!pEntry->bActive && tType.n == pEntry->nType.n)
        {
            nFound = Index_140FADA00(i);
            if (pEntry->nSize < nNeed && !pEntry->Grow(nNeed))
                nFound = (*(Index_140FADA00*)&g_0000000141C48F60);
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
    Entry_140F394A0* pEntry = &pThis->tEntries.pData[nFound.nValue];
    pEntry->bActive = true;
    pEntry->nKey = nKey;
    pResult->nSize = pEntry->nSize;
    pResult->pData = pEntry->pData;
    pResult->nCount = 1;
    pResult->nKind = 5;
    return true;
}
// 0x0000000140F39190
bool sub_0000000140F39190(Table_140F394A0* pThis, TypeId_140F39190 tType, unsigned int nSize, Result_140F394A0* pResult, int nKey)
{
    return Take(pThis, tType, nSize, pResult, nKey);
}
