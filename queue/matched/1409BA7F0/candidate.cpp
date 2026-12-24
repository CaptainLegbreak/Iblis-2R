struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern char g_0000000141678CE8[];   // 0x0000000141678CE8
extern char g_0000000141679460[];   // 0x0000000141679460
extern const char g_0000000141645A60[];   // 0x0000000141645A60

struct sub_00000001409A2A10Strc;
void sub_00000001409EC130(sub_00000001409A2A10Strc* p, unsigned result);   // 0x00000001409EC130

struct Owner_1409BA7F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Release(void* pHandle);
};

struct Allocator_1409BA7F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Resource_1409BA7F0
{
    char aPad00[8];
    void* pHandle;                          // 0x08
    char aPad10[0x18];
    Owner_1409BA7F0* pOwner;                // 0x28
};

struct Device_1409BA7F0
{
    char aPad000[0x390];
    Allocator_1409BA7F0* pAllocator;        // 0x390
    char aPad398[0xB98 - 0x398];
    unsigned int (*pfnDestroy)(void* pObject);   // 0xB98
    char aPadBA0[0xCA8 - 0xBA0];
    char aErrors[0xD40 - 0xCA8];            // 0xCA8
    void* pContext;                         // 0xD40
};

struct Releasable_1409BA7F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct Object_1409BA7F0
{
    const char* pVtbl;                      // 0x00
    char aPad08[0x18];
    const char* pVtbl2;                     // 0x20
    Device_1409BA7F0* pDevice;              // 0x28
    Releasable_1409BA7F0* pView;            // 0x30
    void* pBuffer;                          // 0x38
    char aPad40[0x08];
    long long nCapacity;                    // 0x48 (negative: not owned)
    char aPad50[0x08];
    Resource_1409BA7F0* pResource;          // 0x58
    void* pNative;                          // 0x60
};

// Destructor: releases what the object holds (as 0x1409C4E20 does), frees its owned buffer, then becomes the base.
// 0x00000001409BA7F0
void sub_00000001409BA7F0(Object_1409BA7F0* pThis)
{
    pThis->pVtbl = g_0000000141678CE8;
    pThis->pVtbl2 = g_0000000141679460;
    Resource_1409BA7F0* pResource = pThis->pResource;
    if (pResource)
    {
        Allocator_1409BA7F0* pAllocator = pThis->pDevice->pAllocator;
        pResource->pOwner->Release(pResource->pHandle);
        pAllocator->Free(pResource);
        pThis->pResource = nullptr;
    }
    if (pThis->pNative)
    {
        Device_1409BA7F0* pDevice = pThis->pDevice;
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
    if (pThis->nCapacity >= 0)
    {
        void* pBuffer = pThis->pBuffer;
        sub_0000000140B3AC60()->Free(pBuffer);
        pThis->pBuffer = nullptr;
    }
    pThis->pVtbl = (char*)g_0000000141645A60;
}
