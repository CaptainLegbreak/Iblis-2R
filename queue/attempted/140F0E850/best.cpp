extern "C" long _InterlockedCompareExchange(long volatile* pDestination, long nExchange, long nComparand);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedCompareExchange)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*PFN_Lock_140F0E850)(void* pLock);
extern PFN_Lock_140F0E850 g_00000001415DC898;   // 0x00000001415DC898
// iblis: differs called here with the lock alone (the lock import, taking the critical section)
extern PFN_Lock_140F0E850 g_00000001415DC818;   // 0x00000001415DC818
// iblis: differs called here with the lock alone (the unlock import, leaving the critical section)

struct Item_140F0E850;

struct ItemArray_140F0E850
{
    Item_140F0E850** pData;                 // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
};

bool sub_00000001407E61B0(ItemArray_140F0E850* pArray, unsigned int nCount);   // 0x00000001407E61B0

struct Owner_140F0E850
{
    char aPad00[0x20];
    ItemArray_140F0E850 tPending;           // 0x20
    char aLock[0x28];                       // 0x30
};

struct Item_140F0E850
{
    void* pVtbl;                            // 0x00
    long volatile nRefs;                    // 0x08
    Owner_140F0E850* pOwner;                // 0x10
    char aPad18[0x18];
    long volatile nQueued;                  // 0x30
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// Hands the item back to its owner once: when the queued flag at 0x30 was set, clears it and, under the owner's
// lock, appends the item (with a new reference) to the owner's pending list, growing it by half plus 8.
// 0x0000000140F0E850
void sub_0000000140F0E850(Item_140F0E850* pThis)
{
    if (!_InterlockedCompareExchange(&pThis->nQueued, 0, 1))
        return;
    Owner_140F0E850* pOwner = pThis->pOwner;
    g_00000001415DC898(pOwner->aLock);
    ItemArray_140F0E850* pArray = &pOwner->tPending;
    unsigned int nIndex = pArray->nCount;
    unsigned int nNewCount = nIndex + 1;
    if (nIndex >= pArray->nCapacity)
    {
        unsigned int nNewCapacity;
        if (!nNewCount)
            nNewCapacity = nNewCount + 8;
        else
        {
            nNewCapacity = nNewCount + 8 + (nNewCount >> 1);
            if (nNewCapacity < nNewCount)
                goto unlock;
        }
        if (!sub_00000001407E61B0(pArray, nNewCapacity))
            goto unlock;
    }
    pArray->nCount = nNewCount;
    {
        Item_140F0E850** pSlot = pArray->pData + nIndex;
        if (pSlot)
        {
            *pSlot = pThis;
            _InterlockedIncrement(&pThis->nRefs);
        }
    }
unlock:
    g_00000001415DC818(pOwner->aLock);
}
