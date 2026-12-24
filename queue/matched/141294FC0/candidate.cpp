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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

// The control block of a shared reference.
struct RefCount_141294FC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Dispose();      // 0x10
    virtual void Destroy();      // 0x18
    volatile long nUses;         // 0x08
    volatile long nWeaks;        // 0x0C
};

extern const char g_00000001417099E0[];   // 0x00000001417099E0

struct Object_141294FC0
{
    const void* pVtbl;               // 0x00
    void* pShared;                   // 0x08
    RefCount_141294FC0* pRefCount;   // 0x10
};

// Scalar deleting destructor: drops the shared reference, falls back to the base class's vtable and frees the
// object when asked.
// 0x0000000141294FC0
Object_141294FC0* sub_0000000141294FC0(Object_141294FC0* pObject, unsigned int nFlags)
{
    RefCount_141294FC0* pRef = pObject->pRefCount;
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
    pObject->pVtbl = g_00000001417099E0;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
