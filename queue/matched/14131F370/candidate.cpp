// The scalar deleting destructor, written out: releases the weak and then the shared reference the object holds,
// leaves the base vtable, and frees the object when bit 0 of nFlags is set.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_00000001410EBE00
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator_14131F370()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct SharedPtr_14131F370
{
    void* pObject;                                  // 0x00
    RefCount_00000001410EBE00* pRefCount;           // 0x08

    ~SharedPtr_14131F370()
    {
        RefCount_00000001410EBE00* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct WeakPtr_14131F370
{
    void* pObject;                                  // 0x00
    RefCount_00000001410EBE00* pRefCount;           // 0x08

    ~WeakPtr_14131F370()
    {
        RefCount_00000001410EBE00* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
            pCount->DeleteThis();
    }
};

extern const char g_000000014170B800[];   // 0x000000014170B800

struct Base_14131F370
{
    const void* pVtbl;                              // 0x00

    ~Base_14131F370()
    {
        pVtbl = g_000000014170B800;
    }
};

struct Object_14131F370 : Base_14131F370
{
    SharedPtr_14131F370 tShared;                    // 0x08
    WeakPtr_14131F370 tWeak;                        // 0x18
};

// 0x000000014131F370
Object_14131F370* sub_000000014131F370(Object_14131F370* pObject, unsigned int nFlags)
{
    pObject->~Object_14131F370();
    if (nFlags & 1)
        GetAllocator_14131F370()->Free(pObject);
    return pObject;
}
