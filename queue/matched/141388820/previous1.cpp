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

// A shared pointer's control block.
struct RefCount_141388820
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};

// A shared pointer: drops one use, destroying the object at the last one, then the block at its last weak count.
struct SharedPtr_141388820
{
    void* pObject;                          // 0x00
    RefCount_141388820* pRep;               // 0x08

    ~SharedPtr_141388820()
    {
        if (RefCount_141388820* pBlock = pRep)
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

extern const char g_000000014173CBA8[];   // 0x000000014173CBA8

struct Object_141388820
{
    const void* pVtbl;                      // 0x00
    char gap08[8];
    SharedPtr_141388820 tFirst;             // 0x10
    SharedPtr_141388820 tSecond;            // 0x20
};

// Scalar deleting destructor: releases the two shared pointers (the second first), leaves the base vtable and frees
// the object through the default allocator when bit 0 is set.
// 0x0000000141388820
Object_141388820* sub_0000000141388820(Object_141388820* pThis, unsigned int nFlags)
{
    pThis->tSecond.~SharedPtr_141388820();
    pThis->tFirst.~SharedPtr_141388820();
    pThis->pVtbl = g_000000014173CBA8;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
