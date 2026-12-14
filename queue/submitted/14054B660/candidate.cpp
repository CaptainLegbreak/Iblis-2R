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
struct Object_1406DC730;
void sub_00000001406DC730(Object_1406DC730* pThis);   // 0x00000001406DC730

struct RefCounted_14054B660
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Release();
    int n08;                            // 0x08
    volatile long nRefs;                // 0x0C
};

struct Object_14054B660
{
    char unk0x000[0x160];
    RefCounted_14054B660* pShared;      // 0x160
};

// Scalar deleting destructor: drops the reference at +0x160, runs the base destructor, then frees when bit 0 of
// the flags is set.
// 0x000000014054B660
void* sub_000000014054B660(Object_14054B660* pObject, unsigned int nFlags)
{
    RefCounted_14054B660* pShared = pObject->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        pShared->Release();
    sub_00000001406DC730(reinterpret_cast<Object_1406DC730*>(pObject));
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
