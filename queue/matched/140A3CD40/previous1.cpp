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
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8

// The inlined operator new: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    IAllocator* pAllocator = g_0000000141F2E780;
    if (!pAllocator)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_0000000141F2E6B8;
        g_0000000141F2E780 = pAllocator;
    }
    return pAllocator;
}

extern const char g_0000000141768F50[]; // 0x0000000141768F50
struct sub_0000000140A15620Strc;
void sub_0000000140A5EE70(sub_0000000140A15620Strc* pDevice, unsigned int nResult); // 0x0000000140A5EE70
struct Object_140A3D640;
void sub_0000000140A3D640(Object_140A3D640* pThis); // 0x0000000140A3D640

struct Release_140A3CD40{virtual void Slot0();virtual void Slot1();virtual void Release();};
// The device record: a release callback for native handles, and the error reporter it feeds.
struct Device_140A3CD40
{
    char unk000[0x300];
    unsigned int (*pfnReleaseHandle)(void* pHandle);   // 0x300
    char unk308[0x108];
    char tReporter[0x98];                              // 0x410
    void* p4A8;                                        // 0x4A8
};
struct Object_140A3CD40
{
    const void* pVtbl;                  // 0x00
    char unk08[0x18];
    void* p20;                          // 0x20
    void* p28;                          // 0x28
    void* p30;                          // 0x30
    char unk38[8];
    Device_140A3CD40* pDevice;          // 0x40
    char unk48[0x10];
    Release_140A3CD40* p58;             // 0x58
    char unk60[0x38];
    void* pHandle;                      // 0x98
};

// Scalar deleting destructor: releases the owned object, clears the three pointers, hands the native handle back to
// the device (reporting a 0xBAD... failure code), then runs the base destructor.
// 0x0000000140A3CD40
Object_140A3CD40* sub_0000000140A3CD40(Object_140A3CD40* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141768F50;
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
        Device_140A3CD40* pDevice = pThis->pDevice;
        if (pDevice->p4A8)
        {
            unsigned int nResult = pDevice->pfnReleaseHandle(pThis->pHandle);
            if ((nResult & 0xFFF00000) == 0xBAD00000)
                sub_0000000140A5EE70(reinterpret_cast<sub_0000000140A15620Strc*>(pDevice->tReporter), nResult);
        }
        pThis->pHandle = nullptr;
    }
    sub_0000000140A3D640(reinterpret_cast<Object_140A3D640*>(pThis));
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
