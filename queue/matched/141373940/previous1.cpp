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

struct RefCount_141373940
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};


struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_141373940
{
    const void* pVtbl;                      // 0x00
    char pad08[8];
    void* pText;                            // 0x10
    char pad18[8];
    long long nTextCapacity;                // 0x20 (negative: buffer not owned)
    char pad28[0x28];
    RefCount_141373940* pRefCount;          // 0x50
};

// Scalar deleting destructor: drops the shared reference, frees the owned string, then frees the object when asked.
// 0x0000000141373940
Object_141373940* sub_0000000141373940(Object_141373940* pThis, unsigned int nFlags)
{
    RefCount_141373940* pRefCount = pThis->pRefCount;
    if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
    {
        RefCount_141373940* pCount = pRefCount;
        pCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRefCount->DeleteThis();
    }
    if (pThis->nTextCapacity >= 0)
    {
        void* pText = pThis->pText;
        sub_0000000140BB4BD0()->Free(pText);
    }
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
