extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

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

struct RefCount_14143B560
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

extern const char g_0000000141812CD0[];   // 0x0000000141812CD0

struct Object_14143B560
{
    const void* pVtbl;                      // 0x000
    char pad008[0xE8];
    RefCount_14143B560* pRefCount;          // 0x0F0
};

void sub_0000000141439490(Object_14143B560* pThis);   // 0x0000000141439490

// Scalar deleting destructor: drops the shared reference, runs the base destructor, then frees the object when
// asked.
// 0x000000014143B560
Object_14143B560* sub_000000014143B560(Object_14143B560* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141812CD0;
    RefCount_14143B560* pRefCount = pThis->pRefCount;
    if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
    {
        RefCount_14143B560* pCount = pRefCount;
        pCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRefCount->DeleteThis();
    }
    sub_0000000141439490(pThis);
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
