struct IAllocator_415AEB00;
struct IAllocatorVtbl_415AEB00
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_415AEB00* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Owner_14052A370 { char unk0x00[0x40]; };
void sub_000000014052A370(Owner_14052A370* pOwner);   // 0x000000014052A370

struct Entry_140538340
{
    unsigned long long nKey;                // 0x00
    Owner_14052A370 value;                  // 0x08
};
Entry_140538340* sub_0000000140538340(Entry_140538340* pFirst, Entry_140538340* pLast, Entry_140538340* pDest);   // 0x0000000140538340

struct Vector_140533F80
{
    Entry_140538340* pData;                     // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the storage to hold at least nRequired entries (by half again at least), copying the entries over and
// destroying the old ones.
// 0x0000000140533F80
void Vector_140533F80::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = (nCapacity >> 1) + nCapacity;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
        Entry_140538340* pNew = (Entry_140538340*)pfnAlloc(pAllocator, nNew * sizeof(Entry_140538340), 0x10);
        sub_0000000140538340(pData, pData + nSize, pNew);
        for (Entry_140538340* p = pData, *pEnd = pData + nSize; p != pEnd; ++p)
            sub_000000014052A370(&p->value);
        if (!bNotOwned)
        {
            Entry_140538340* pOld = pData;
            IAllocator_415AEB00* pFreeAllocator = sub_0000000140BB4BD0();
            pFreeAllocator->pVtbl->Free(pFreeAllocator, pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
