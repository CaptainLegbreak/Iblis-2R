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
struct Object_14066CB00;
void sub_000000014066CB00(Object_14066CB00* pThis);   // 0x000000014066CB00

struct RefCounted_1404DCE00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Release();
    int n08;                            // 0x08
    volatile long nRefs;                // 0x0C
};

struct Object_1404DCE00
{
    char unk0x000[0x160];
    RefCounted_1404DCE00* pShared;      // 0x160
};

// Scalar deleting destructor: drops the reference at +0x160, runs the base destructor, then frees when bit 0 of
// the flags is set.
// 0x00000001404DCE00
void* sub_00000001404DCE00(Object_1404DCE00* pObject, unsigned int nFlags)
{
    RefCounted_1404DCE00* pShared = pObject->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        pShared->Release();
    sub_000000014066CB00(reinterpret_cast<Object_14066CB00*>(pObject));
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
