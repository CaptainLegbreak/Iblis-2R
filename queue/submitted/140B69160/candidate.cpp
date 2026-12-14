struct IAllocator_140B69160
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

// A block together with the allocator that owns it.
struct Owned_140B69160
{
    IAllocator_140B69160* pAllocator;   // 0x00
    void* pMemory;                      // 0x08
    char pad10[0x20 - 0x10];
};

struct Object_140B69160
{
    char pad00[0x08];
    IAllocator_140B69160* pAllocator;   // 0x08
    void* pMemory;                      // 0x10
    char pad18[0x20 - 0x18];
    IAllocator_140B69160* pListAllocator;   // 0x20
    Owned_140B69160* pList;             // 0x28
    unsigned int nListCount;            // 0x30
};

// Frees the object, its list of owned blocks and its own block.
// 0x0000000140B69160
void sub_0000000140B69160(IAllocator_140B69160* pAllocator, Object_140B69160* pObject)
{
    if (!pObject)
        return;
    Owned_140B69160* pItem = pObject->pList;
    unsigned int nCount = pObject->nListCount;
    for (unsigned int i = 0; i < nCount; ++i, ++pItem)
        pItem->pAllocator->Free(pItem->pMemory);
    pObject->pListAllocator->Free(pObject->pList);
    pObject->pAllocator->Free(pObject->pMemory);
    pAllocator->Free(pObject);
}
