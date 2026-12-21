// Grows the array's storage to hold at least nWanted elements (half again as much, or nWanted if that is more):
// copies the elements into new storage from the default allocator, destroys the old ones and frees the old storage
// unless it was not owned (top bit of the capacity word).
struct Element_0000000140C103E0;
Element_0000000140C103E0* sub_0000000140C103E0(const Element_0000000140C103E0* pFirst, const Element_0000000140C103E0* pLast, Element_0000000140C103E0* pDest);   // 0x0000000140C103E0
struct Element_1406AEC90;
void sub_00000001406AEC90(Element_1406AEC90* pFirst, Element_1406AEC90* pLast);   // 0x00000001406AEC90

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pReserved0)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlign);   // +0x08
};
struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

struct Item_140C43F60 { char aData[0x228]; };

struct Array_140C43F60
{
    Item_140C43F60* pData;                      // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nWanted);
};

// 0x0000000140C43F60
void Array_140C43F60::Reserve(unsigned long long nWanted)
{
    if (nWanted <= nCapacity)
        return;
    unsigned long long nNew = nCapacity + (nCapacity >> 1);
    if (nNew < nWanted)
        nNew = nWanted;
    nCapacity = nNew;
    DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
    auto pfnAlloc = pAllocator->pVTable->pfAlloc;
    Item_140C43F60* pNew = (Item_140C43F60*)pfnAlloc(pAllocator, nNew * sizeof(Item_140C43F60), 16);
    sub_0000000140C103E0((Element_0000000140C103E0*)pData, (Element_0000000140C103E0*)(pData + nSize), (Element_0000000140C103E0*)pNew);
    sub_00000001406AEC90((Element_1406AEC90*)pData, (Element_1406AEC90*)(pData + nSize));
    if (!bNotOwned)
    {
        Item_140C43F60* pOld = pData;
        sub_0000000140BB4BD0()->Free(pOld);
    }
    pData = pNew;
    bNotOwned = 0;
}
