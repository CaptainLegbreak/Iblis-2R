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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_0000000140FF6ED0
{
    virtual void Slot0();
    virtual void Destroy();
    long volatile nRefs;   // 0x08
};

struct Object_0000000140FF6ED0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x20 - 0x08];
    Shared_0000000140FF6ED0* pShared;       // 0x20
};

// Scalar deleting destructor: drops the shared reference at +0x20, then frees through the default allocator when bit 0 is set.
// 0x0000000140FF6ED0
Object_0000000140FF6ED0* sub_0000000140FF6ED0(Object_0000000140FF6ED0* pThis, unsigned int nFlags)
{
    Shared_0000000140FF6ED0* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        pShared->Destroy();
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
