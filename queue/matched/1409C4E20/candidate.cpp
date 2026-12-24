struct sub_00000001409A2A10Strc;
void sub_00000001409EC130(sub_00000001409A2A10Strc* p, unsigned result);   // 0x00000001409EC130

struct Owner_1409C4E20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Release(void* pHandle);
};

struct Allocator_1409C4E20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Resource_1409C4E20
{
    char aPad00[8];
    void* pHandle;                          // 0x08
    char aPad10[0x18];
    Owner_1409C4E20* pOwner;                // 0x28
};

struct Device_1409C4E20
{
    char aPad000[0x390];
    Allocator_1409C4E20* pAllocator;        // 0x390
    char aPad398[0xB98 - 0x398];
    unsigned int (*pfnDestroy)(void* pObject);   // 0xB98
    char aPadBA0[0xCA8 - 0xBA0];
    char aErrors[0xD40 - 0xCA8];            // 0xCA8
    void* pContext;                         // 0xD40
};

struct Releasable_1409C4E20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct Object_1409C4E20
{
    char aPad00[0x28];
    Device_1409C4E20* pDevice;              // 0x28
    Releasable_1409C4E20* pView;            // 0x30
    char aPad38[0x20];
    Resource_1409C4E20* pResource;          // 0x58
    void* pNative;                          // 0x60
};

// Releases what the object holds: its resource (handle back to its owner, memory back to the device's allocator), its
// native object (reporting a 0xBADxxxxx result while the device has a context) and its view.
// 0x00000001409C4E20
void sub_00000001409C4E20(Object_1409C4E20* pThis)
{
    Resource_1409C4E20* pResource = pThis->pResource;
    if (pResource)
    {
        Allocator_1409C4E20* pAllocator = pThis->pDevice->pAllocator;
        pResource->pOwner->Release(pResource->pHandle);
        pAllocator->Free(pResource);
        pThis->pResource = nullptr;
    }
    if (pThis->pNative)
    {
        Device_1409C4E20* pDevice = pThis->pDevice;
        if (pDevice->pContext)
        {
            unsigned int nResult = pDevice->pfnDestroy(pThis->pNative);
            if ((nResult & 0xFFF00000) == 0xBAD00000)
                sub_00000001409EC130((sub_00000001409A2A10Strc*)pDevice->aErrors, nResult);
        }
        pThis->pNative = nullptr;
    }
    if (pThis->pView)
    {
        pThis->pView->Release();
        pThis->pView = nullptr;
    }
}
