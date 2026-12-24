// 0x00000001412F5E20  scalar deleting destructor: releases the shared reference at +0x40 (destroying the
// object on the last use and the control block on the last weak), then frees the object through the shared allocator
// when bit 0 of the flags is set.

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

struct RefCount_1412F5E20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Object_1412F5E20
{
    char aUnk00[0x40];
    RefCount_1412F5E20* pRep;   // 0x40
};

// 0x00000001412F5E20
Object_1412F5E20* sub_00000001412F5E20(Object_1412F5E20* pObject, unsigned int nFlags)
{
    RefCount_1412F5E20* pRep = pObject->pRep;
    if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
    {
        pRep->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
