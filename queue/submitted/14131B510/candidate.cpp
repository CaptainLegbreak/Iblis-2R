extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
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

// The control block of a shared reference.
struct RefCount_14131B510
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Dispose();      // 0x10
    virtual void Destroy();      // 0x18
    volatile long nUses;         // 0x08
    volatile long nWeaks;        // 0x0C
};

extern const char g_00000001417F6F88[];   // 0x00000001417F6F88

struct Object_14131B510
{
    const void* pVtbl;               // 0x00
    void* pShared;                   // 0x08
    RefCount_14131B510* pRefCount;   // 0x10
};

// Scalar deleting destructor: drops the shared reference, falls back to the base class's vtable and frees the
// object when asked.
// 0x000000014131B510
Object_14131B510* sub_000000014131B510(Object_14131B510* pObject, unsigned int nFlags)
{
    RefCount_14131B510* pRef = pObject->pRefCount;
    if (pRef)
    {
        if (_InterlockedExchangeAdd(&pRef->nUses, -1) == 1)
        {
            pRef->Dispose();
            long n = _InterlockedExchangeAdd(&pRef->nWeaks, -1);
            if (n - 1 == 0)
                pRef->Destroy();
        }
    }
    pObject->pVtbl = g_00000001417F6F88;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
