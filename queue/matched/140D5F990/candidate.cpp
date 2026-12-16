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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct RefCount_140D5F990
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

extern const char g_0000000141718768[];   // 0x0000000141718768

struct Object_140D5F990
{
    const void* pVtbl;                      // 0x00
    char aUnk08[0x18 - 0x08];
    void* pObject;                          // 0x18
    RefCount_140D5F990* pRep;               // 0x20, weak reference
};

// Scalar deleting destructor: drops the weak reference, sets the base vtable, then frees the object through the shared
// allocator when bit 0 of the flags is set.
// 0x0000000140D5F990
Object_140D5F990* sub_0000000140D5F990(Object_140D5F990* pObject, unsigned int nFlags)
{
    RefCount_140D5F990* pRep = pObject->pRep;
    if (pRep && _InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
        pRep->DeleteThis();
    pObject->pVtbl = g_0000000141718768;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
