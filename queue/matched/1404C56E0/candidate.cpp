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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Owner_1404BBA90 { char unk0x00[0x40]; };
void sub_00000001404BBA90(Owner_1404BBA90* pOwner);   // 0x00000001404BBA90

struct Item_1404CF220
{
    unsigned long long nKey;                // 0x00
    Owner_1404BBA90 value;                  // 0x08
};
Item_1404CF220* sub_00000001404C9AA0(Item_1404CF220* pFirst, Item_1404CF220* pLast, Item_1404CF220* pDest);   // 0x00000001404C9AA0

struct Vector_1404C56E0
{
    Item_1404CF220* pData;                     // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the storage to hold at least nRequired entries (by half again at least), copying the entries over and
// destroying the old ones.
// 0x00000001404C56E0
void Vector_1404C56E0::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = (nCapacity >> 1) + nCapacity;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
        Item_1404CF220* pNew = (Item_1404CF220*)pfnAlloc(pAllocator, nNew * sizeof(Item_1404CF220), 0x10);
        sub_00000001404C9AA0(pData, pData + nSize, pNew);
        for (Item_1404CF220* p = pData, *pEnd = pData + nSize; p != pEnd; ++p)
            sub_00000001404BBA90(&p->value);
        if (!bNotOwned)
        {
            Item_1404CF220* pOld = pData;
            IAllocator_415AEB00* pFreeAllocator = sub_0000000140B3AC60();
            pFreeAllocator->pVtbl->Free(pFreeAllocator, pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
