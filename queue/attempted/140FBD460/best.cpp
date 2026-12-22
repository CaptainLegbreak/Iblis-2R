#include <new>
// An index into an array; the shared invalid one means "none".
struct Index_140FBD460
{
    unsigned int nIndex;

    Index_140FBD460() : nIndex(0xFFFFFFFF) {}
    Index_140FBD460(unsigned int n) : nIndex(n) {}


    bool operator==(const Index_140FBD460& t) const { return nIndex == t.nIndex; }
    bool Valid() const;
};
extern Index_140FBD460 g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int
inline bool Index_140FBD460::Valid() const { return !(*this == g_0000000141D38140); }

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

__forceinline void Free(void* pMemory, int nFlags)
{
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
struct Entry_140FBD770
{
    bool bActive;                    // 0x00
    int nType;                       // 0x04
    unsigned int nSize;              // 0x08
    int nKey;                        // 0x0C
    void* pData;                     // 0x10

    Entry_140FBD770() : bActive(false), nType(0), nSize(0), nKey(-1), pData(nullptr) {}
    ~Entry_140FBD770()
    {
        if (pData)
            Free(pData, 2);
        pData = nullptr;
    }

    __forceinline bool Allocate2(int nTypeIn, unsigned int nSizeIn)
    {
        nType = nTypeIn;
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
    __forceinline Index_140FBD460 Add()
    {
        unsigned int nIndex = nSize;
        if (nIndex >= nCapacity && !Reserve(nIndex + 1))
            return g_0000000141D38140;
        nSize = nIndex + 1;
        void* pSlot = &pData[nIndex];
        if (pSlot)
            new (pSlot) Entry_140FBD770;
        return Index_140FBD460(nIndex);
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
};

// The search itself, with copies of its arguments.
struct Take_140FBD460
{
    Table_140FBD770*& pThis;
    int nType;
    unsigned int nSize;
    Result_140FBD770* pResult;
    int nKey;

    __forceinline bool operator()()
    {
    pResult->nSize = 0;
    pResult->nCount = 0;
    pResult->pData = nullptr;
    pResult->nKind = 0;
    Index_140FBD460 nFound = Index_140FBD460(0xFFFFFFFF);
    for (unsigned int i = 0; i < pThis->tEntries.nSize; ++i)
    {
        Entry_140FBD770* pEntry = &pThis->tEntries.pData[i];
        if (!pEntry->bActive && nType == pEntry->nType)
        {
            nFound = Index_140FBD460(i);
            if (pEntry->nSize < nSize && !pEntry->Grow(nSize))
                nFound = g_0000000141D38140;
            break;
        }
    }
    if (!nFound.Valid())
    {
        nFound = pThis->tEntries.Add();
        for (int k = 0; k < 1; ++k)
            ;
        if (!nFound.Valid())
            return false;
        if (!pThis->tEntries.pData[nFound.nIndex].Allocate2(nType, ((nSize >= 0x100 ? nSize : 0x100) + 63) & ~63u))
        {
            pThis->tEntries.Remove(nFound.nIndex);
            return false;
        }
    }
    Entry_140FBD770* pEntry = &pThis->tEntries.pData[nFound.nIndex];
    pEntry->bActive = true;
    pEntry->nKey = nKey;
    pResult->nSize = pEntry->nSize;
    pResult->pData = pEntry->pData;
    pResult->nCount = 1;
    pResult->nKind = 5;
    return true;
    }
};

// Hands out a block of at least nSize bytes for this type and key: an idle one of the type, grown when it is too small,
// or a new one. False when memory runs out.
// 0x0000000140FBD460
bool sub_0000000140FBD460(Table_140FBD770* pThis, int nType, unsigned int nSize, Result_140FBD770* pResult, int nKey)
{
    return Take_140FBD460{pThis, nType, nSize, pResult, nKey}();
}
