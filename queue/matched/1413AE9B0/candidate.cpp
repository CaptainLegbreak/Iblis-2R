// The scalar deleting destructor, written out: releases the weak and then the shared reference the object holds,
// leaves the base vtable, and frees the object when bit 0 of nFlags is set.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_00000001411702B0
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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator_1413AE9B0()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct SharedPtr_1413AE9B0
{
    void* pObject;                                  // 0x00
    RefCount_00000001411702B0* pRefCount;           // 0x08

    ~SharedPtr_1413AE9B0()
    {
        RefCount_00000001411702B0* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct WeakPtr_1413AE9B0
{
    void* pObject;                                  // 0x00
    RefCount_00000001411702B0* pRefCount;           // 0x08

    ~WeakPtr_1413AE9B0()
    {
        RefCount_00000001411702B0* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
            pCount->DeleteThis();
    }
};

extern const char g_00000001417F8E48[];   // 0x00000001417F8E48

struct Base_1413AE9B0
{
    const void* pVtbl;                              // 0x00

    ~Base_1413AE9B0()
    {
        pVtbl = g_00000001417F8E48;
    }
};

struct Object_1413AE9B0 : Base_1413AE9B0
{
    SharedPtr_1413AE9B0 tShared;                    // 0x08
    WeakPtr_1413AE9B0 tWeak;                        // 0x18
};

// 0x00000001413AE9B0
Object_1413AE9B0* sub_00000001413AE9B0(Object_1413AE9B0* pObject, unsigned int nFlags)
{
    pObject->~Object_1413AE9B0();
    if (nFlags & 1)
        GetAllocator_1413AE9B0()->Free(pObject);
    return pObject;
}
