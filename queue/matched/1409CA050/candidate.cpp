struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448

// The inlined operator new: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
        g_pAllocator = pAllocator;
    }
    return pAllocator;
}

extern const char g_000000014167BB28[]; // 0x000000014167BB28
struct sub_00000001409A2A10Strc;
void sub_00000001409EC130(sub_00000001409A2A10Strc* pDevice, unsigned int nResult); // 0x00000001409EC130
struct Object_1409CA950;
void sub_00000001409CA950(Object_1409CA950* pThis); // 0x00000001409CA950

struct Release_1409CA050{virtual void Slot0();virtual void Slot1();virtual void Release();};
// The device record: a release callback for native handles, and the error reporter it feeds.
struct Device_1409CA050
{
    char unk000[0x300];
    unsigned int (*pfnReleaseHandle)(void* pHandle);   // 0x300
    char unk308[0x108];
    char tReporter[0x98];                              // 0x410
    void* p4A8;                                        // 0x4A8
};
struct Object_1409CA050
{
    const void* pVtbl;                  // 0x00
    char unk08[0x18];
    void* p20;                          // 0x20
    void* p28;                          // 0x28
    void* p30;                          // 0x30
    char unk38[8];
    Device_1409CA050* pDevice;          // 0x40
    char unk48[0x10];
    Release_1409CA050* p58;             // 0x58
    char unk60[0x38];
    void* pHandle;                      // 0x98
};

// Scalar deleting destructor: releases the owned object, clears the three pointers, hands the native handle back to
// the device (reporting a 0xBAD... failure code), then runs the base destructor.
// 0x00000001409CA050
Object_1409CA050* sub_00000001409CA050(Object_1409CA050* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_000000014167BB28;
    if (pThis->p58)
    {
        pThis->p58->Release();
        pThis->p58 = nullptr;
    }
    pThis->p20 = nullptr;
    pThis->p28 = nullptr;
    pThis->p30 = nullptr;
    if (pThis->pHandle)
    {
        Device_1409CA050* pDevice = pThis->pDevice;
        if (pDevice->p4A8)
        {
            unsigned int nResult = pDevice->pfnReleaseHandle(pThis->pHandle);
            if ((nResult & 0xFFF00000) == 0xBAD00000)
                sub_00000001409EC130(reinterpret_cast<sub_00000001409A2A10Strc*>(pDevice->tReporter), nResult);
        }
        pThis->pHandle = nullptr;
    }
    sub_00000001409CA950(reinterpret_cast<Object_1409CA950*>(pThis));
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
