struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern char g_0000000141765F18[];   // 0x0000000141765F18
extern char g_0000000141766690[];   // 0x0000000141766690
extern const char g_00000001417320E0[];   // 0x00000001417320E0

struct sub_0000000140A15620Strc;
void sub_0000000140A5EE70(sub_0000000140A15620Strc* p, unsigned result);   // 0x0000000140A5EE70

struct Owner_140A2D400
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Release(void* pHandle);
};

struct Allocator_140A2D400
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Resource_140A2D400
{
    char aPad00[8];
    void* pHandle;                          // 0x08
    char aPad10[0x18];
    Owner_140A2D400* pOwner;                // 0x28
};

struct Device_140A2D400
{
    char aPad000[0x390];
    Allocator_140A2D400* pAllocator;        // 0x390
    char aPad398[0xB98 - 0x398];
    unsigned int (*pfnDestroy)(void* pObject);   // 0xB98
    char aPadBA0[0xCA8 - 0xBA0];
    char aErrors[0xD40 - 0xCA8];            // 0xCA8
    void* pContext;                         // 0xD40
};

struct Releasable_140A2D400
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct Object_140A2D400
{
    const char* pVtbl;                      // 0x00
    char aPad08[0x18];
    const char* pVtbl2;                     // 0x20
    Device_140A2D400* pDevice;              // 0x28
    Releasable_140A2D400* pView;            // 0x30
    void* pBuffer;                          // 0x38
    char aPad40[0x08];
    long long nCapacity;                    // 0x48 (negative: not owned)
    char aPad50[0x08];
    Resource_140A2D400* pResource;          // 0x58
    void* pNative;                          // 0x60
};

// Destructor: releases what the object holds (as 0x140A37B10 does), frees its owned buffer, then becomes the base.
// 0x0000000140A2D400
void sub_0000000140A2D400(Object_140A2D400* pThis)
{
    pThis->pVtbl = g_0000000141765F18;
    pThis->pVtbl2 = g_0000000141766690;
    Resource_140A2D400* pResource = pThis->pResource;
    if (pResource)
    {
        Allocator_140A2D400* pAllocator = pThis->pDevice->pAllocator;
        pResource->pOwner->Release(pResource->pHandle);
        pAllocator->Free(pResource);
        pThis->pResource = nullptr;
    }
    if (pThis->pNative)
    {
        Device_140A2D400* pDevice = pThis->pDevice;
        if (pDevice->pContext)
        {
            unsigned int nResult = pDevice->pfnDestroy(pThis->pNative);
            if ((nResult & 0xFFF00000) == 0xBAD00000)
                sub_0000000140A5EE70((sub_0000000140A15620Strc*)pDevice->aErrors, nResult);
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
        sub_0000000140BB4BD0()->Free(pBuffer);
        pThis->pBuffer = nullptr;
    }
    pThis->pVtbl = (char*)g_00000001417320E0;
}
