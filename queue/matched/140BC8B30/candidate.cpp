// Grows the array's storage to hold at least nWanted elements (half again as much, or nWanted if that is more):
// copies the elements into new storage from the default allocator, destroys the old ones and frees the old storage
// unless it was not owned (top bit of the capacity word).
struct Element_0000000140B95720;
Element_0000000140B95720* sub_0000000140B95720(const Element_0000000140B95720* pFirst, const Element_0000000140B95720* pLast, Element_0000000140B95720* pDest);   // 0x0000000140B95720
struct Element_14063F490;
void sub_000000014063F490(Element_14063F490* pFirst, Element_14063F490* pLast);   // 0x000000014063F490

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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

struct Item_140BC8B30 { char aData[0x208]; };

struct Array_140BC8B30
{
    Item_140BC8B30* pData;                      // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nWanted);
};

// 0x0000000140BC8B30
void Array_140BC8B30::Reserve(unsigned long long nWanted)
{
    if (nWanted <= nCapacity)
        return;
    unsigned long long nNew = nCapacity + (nCapacity >> 1);
    if (nNew < nWanted)
        nNew = nWanted;
    nCapacity = nNew;
    DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140B3AC60());
    auto pfnAlloc = pAllocator->pVTable->pfAlloc;
    Item_140BC8B30* pNew = (Item_140BC8B30*)pfnAlloc(pAllocator, nNew * sizeof(Item_140BC8B30), 16);
    sub_0000000140B95720((Element_0000000140B95720*)pData, (Element_0000000140B95720*)(pData + nSize), (Element_0000000140B95720*)pNew);
    sub_000000014063F490((Element_14063F490*)pData, (Element_14063F490*)(pData + nSize));
    if (!bNotOwned)
    {
        Item_140BC8B30* pOld = pData;
        sub_0000000140B3AC60()->Free(pOld);
    }
    pData = pNew;
    bNotOwned = 0;
}
