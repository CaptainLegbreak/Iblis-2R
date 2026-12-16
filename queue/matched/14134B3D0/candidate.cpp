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

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Object_14134B3D0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x20 - 0x08];
    RefCount_0000000140847080* pRefCount;   // 0x20 (weak reference)
};

// Scalar deleting destructor: drops the weak reference at +0x20, then frees through the default allocator when bit 0 is set.
// 0x000000014134B3D0
Object_14134B3D0* sub_000000014134B3D0(Object_14134B3D0* pThis, unsigned int nFlags)
{
    RefCount_0000000140847080* pCount = pThis->pRefCount;
    if (pCount && _InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
        pCount->DeleteThis();
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
