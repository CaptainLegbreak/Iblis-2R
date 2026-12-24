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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Object_1412B98B0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x18 - 0x08];
    RefCount_00000001407D5F40* pRefCount;   // 0x18 (weak reference)
};

// Scalar deleting destructor: drops the weak reference at +0x18, then frees through the default allocator when bit 0 is set.
// 0x00000001412B98B0
Object_1412B98B0* sub_00000001412B98B0(Object_1412B98B0* pThis, unsigned int nFlags)
{
    RefCount_00000001407D5F40* pCount = pThis->pRefCount;
    if (pCount && _InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
        pCount->DeleteThis();
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
