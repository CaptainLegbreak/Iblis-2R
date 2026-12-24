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

// A shared pointer's control block.
struct RefCount_1412F9D50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};

// A shared pointer: drops one use, destroying the object at the last one, then the block at its last weak count.
struct SharedPtr_1412F9D50
{
    void* pObject;                          // 0x00
    RefCount_1412F9D50* pRep;               // 0x08

    ~SharedPtr_1412F9D50()
    {
        if (RefCount_1412F9D50* pBlock = pRep)
        {
            if (_InterlockedExchangeAdd(&pBlock->nUses, -1) == 1)
            {
                pBlock->Destroy();
                long nOld = _InterlockedExchangeAdd(&pBlock->nWeaks, -1);
                if (nOld - 1 == 0)
                    pBlock->DeleteThis();
            }
        }
    }
};

extern const char g_000000014164FF38[];   // 0x000000014164FF38

struct Object_1412F9D50
{
    const void* pVtbl;                      // 0x00
    char gap08[8];
    SharedPtr_1412F9D50 tFirst;             // 0x10
    SharedPtr_1412F9D50 tSecond;            // 0x20
};

// Scalar deleting destructor: releases the two shared pointers (the second first), leaves the base vtable and frees
// the object through the default allocator when bit 0 is set.
// 0x00000001412F9D50
Object_1412F9D50* sub_00000001412F9D50(Object_1412F9D50* pThis, unsigned int nFlags)
{
    pThis->tSecond.~SharedPtr_1412F9D50();
    pThis->tFirst.~SharedPtr_1412F9D50();
    pThis->pVtbl = g_000000014164FF38;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
