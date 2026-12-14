// Scalar deleting destructor of an object holding one counted reference.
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

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_00000001417555F0[];   // 0x00000001417555F0

struct RefCounted_1407D7180
{
    virtual void Destroy(int nFlags);       // slot 0
    char pad08[0x18 - 0x08];
    int nRefs;                              // 0x18
};

struct Object_1407D7180
{
    const void* pVtbl;                      // 0x00
    char pad08[0x10 - 0x08];
    RefCounted_1407D7180* pShared;          // 0x10
};

// Scalar deleting destructor: drops the reference on the shared object (destroying it on the last one), then frees
// through the default allocator when bit 0 is set.
// 0x00000001407D7180
Object_1407D7180* sub_00000001407D7180(Object_1407D7180* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417555F0;
    RefCounted_1407D7180* pShared = pThis->pShared;
    if (pShared)
    {
        if (--pShared->nRefs <= 0)
            pShared->Destroy(1);
        pThis->pShared = nullptr;
    }
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
