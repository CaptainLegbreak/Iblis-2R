extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct RefCount_140BF4140
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Object_140BF4140
{
    const void* pVtbl;                      // 0x00
    char aUnk08[0x10 - 0x08];
    void* pObject;                          // 0x10
    RefCount_140BF4140* pRep;               // 0x18, weak reference
};

// Scalar deleting destructor: drops the weak reference, then frees the object through the shared allocator when bit 0
// of the flags is set.
// 0x0000000140BF4140
Object_140BF4140* sub_0000000140BF4140(Object_140BF4140* pObject, unsigned int nFlags)
{
    RefCount_140BF4140* pRep = pObject->pRep;
    if (pRep && _InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
        pRep->DeleteThis();
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
