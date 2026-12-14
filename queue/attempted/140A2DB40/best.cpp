// Forwards a copy between two items to the device (source and destination handles plus three region values), then
// refreshes each item's attached resource in the cache.
struct Resource_140A2DB40
{
    void* pVtable;
    void* pData;
};
void sub_0000000140A1EA30(void* pCache, Resource_140A2DB40* pResource);   // 0x0000000140A1EA30

struct Item_140A2DB40
{
    char pad00[0x08];
    void* pHandle;                          // 0x08
    char pad10[0x60 - 0x10];
    Resource_140A2DB40* pResource;          // 0x60
};

struct Region_140A2DB40
{
    int n0;
    int n4;
    int n8;
};

struct IDevice_140A2DB40
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Copy(void* pDestHandle, int n4, void* pSourceHandle, int n0, int n8);   // 0x78
};

struct Context_140A2DB40
{
    char pad00[0x10];
    IDevice_140A2DB40* pDevice;             // 0x10
    char pad18[0x38 - 0x18];
    void* pCache;                           // 0x38
};

// 0x0000000140A2DB40
void sub_0000000140A2DB40(Context_140A2DB40* pThis, Item_140A2DB40* pSource, Item_140A2DB40* pDest, const Region_140A2DB40* pRegion)
{
    pThis->pDevice->Copy(pDest->pHandle, pRegion->n4, pSource->pHandle, pRegion->n0, pRegion->n8);
    if (pSource->pResource && pSource->pResource->pData)
        sub_0000000140A1EA30(pThis->pCache, pSource->pResource);
    if (pDest->pResource && pDest->pResource->pData)
        sub_0000000140A1EA30(pThis->pCache, pDest->pResource);
}
