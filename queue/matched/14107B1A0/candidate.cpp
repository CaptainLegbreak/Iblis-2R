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

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_000000014107B1A0
{
    virtual void Slot0();
    virtual void Destroy();
    long volatile nRefs;   // 0x08
};

struct Object_000000014107B1A0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x20 - 0x08];
    Shared_000000014107B1A0* pShared;       // 0x20
};

// Scalar deleting destructor: drops the shared reference at +0x20, then frees through the default allocator when bit 0 is set.
// 0x000000014107B1A0
Object_000000014107B1A0* sub_000000014107B1A0(Object_000000014107B1A0* pThis, unsigned int nFlags)
{
    Shared_000000014107B1A0* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        pShared->Destroy();
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
