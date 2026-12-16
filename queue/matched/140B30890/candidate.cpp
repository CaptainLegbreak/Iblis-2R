struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_0000000141777508[];   // 0x0000000141777508
extern const char g_0000000141718768[];   // 0x0000000141718768

struct Object_140B30890
{
    const void* pVtbl;                  // 0x00
    char unk0x08[0x10];
    void (*pfnRelease)(void* pUser);    // 0x18
    void* pUser;                        // 0x20
};

// Scalar deleting destructor: runs the release callback, drops to the base vtable, then frees through the default allocator.
// 0x0000000140B30890
Object_140B30890* sub_0000000140B30890(Object_140B30890* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141777508;
    if (pObject->pfnRelease)
        pObject->pfnRelease(pObject->pUser);
    pObject->pVtbl = g_0000000141718768;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
