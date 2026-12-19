// Reserves capacity for 0x30-byte {id, string} entries: grows by half, moves every entry
// into the new block, releases the old strings and the old block when they are owned.

struct IAllocator_415AEB00;
struct AllocatorVtbl_140C1A680 { void* slots[1]; void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots10[2]; void (*Free)(IAllocator_415AEB00*, void*); };
struct IAllocator_415AEB00 { AllocatorVtbl_140C1A680* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_000000014005D060
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    // 0x000000014005D060
    String_000000014005D060(String_000000014005D060&& other);
};

struct Entry_140C1A680
{
    int nId;
    String_000000014005D060 sName;
};

struct Array_140C1A680
{
    Entry_140C1A680* pData;
    unsigned long long nCount;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
};

static __forceinline void DestroyEntries_140C1A680(Entry_140C1A680* pBegin, Entry_140C1A680* pEnd)
{
    for (; pBegin != pEnd; ++pBegin)
    {
        if (!pBegin->sName.bNotOwned)
        {
            char* pOld = pBegin->sName.pData;
            IAllocator_415AEB00* pFreeAlloc = sub_0000000140BB4BD0();
            pFreeAlloc->pVtbl->Free(pFreeAlloc, pOld);
        }
    }
}

// 0x0000000140C1A680
void sub_0000000140C1A680(Array_140C1A680* pThis, unsigned long long nRequired)
{
    if (nRequired > pThis->nCapacity)
    {
        unsigned long long nCapacity = (pThis->nCapacity >> 1) + pThis->nCapacity;
        if (nCapacity < nRequired)
            nCapacity = nRequired;
        pThis->nCapacity = nCapacity;
        IAllocator_415AEB00* pAlloc = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAlloc->pVtbl->Allocate;
        Entry_140C1A680* pNew = (Entry_140C1A680*)pfnAlloc(pAlloc, nCapacity * sizeof(Entry_140C1A680), 16);
        Entry_140C1A680* pDest = pNew;
        for (Entry_140C1A680* pSrc = pThis->pData, *pEnd = pThis->pData + pThis->nCount; pSrc != pEnd; ++pSrc, ++pDest)
        {
            pDest->nId = pSrc->nId;
            pDest->sName.String_000000014005D060::String_000000014005D060(static_cast<String_000000014005D060&&>(pSrc->sName));
        }
        DestroyEntries_140C1A680(pThis->pData, pThis->pData + pThis->nCount);
        if (!pThis->bNotOwned)
        {
            Entry_140C1A680* pOld = pThis->pData;
            IAllocator_415AEB00* pFreeAlloc = sub_0000000140BB4BD0();
            pFreeAlloc->pVtbl->Free(pFreeAlloc, pOld);
        }
        pThis->pData = pNew;
        pThis->bNotOwned = 0;
    }
}
