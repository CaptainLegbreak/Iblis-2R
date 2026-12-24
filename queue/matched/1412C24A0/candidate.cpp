extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RefCount_1412C24A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();      // 0x10
    virtual void DeleteThis();   // 0x18
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Holder_1412C24A0
{
    char pad0[0x10];
    void* pWatched;                  // 0x10
    RefCount_1412C24A0* pRep;        // 0x18   weak reference
    void* pData;                     // 0x20
    long long nCount;                // 0x28
    long long nCapacity;             // 0x30   negative: storage not owned
};

// Destructor body: frees owned storage, then drops the weak reference.
// 0x00000001412C24A0
void sub_00000001412C24A0(Holder_1412C24A0* pHolder)
{
    if (pHolder->nCapacity >= 0)
    {
        void* pData = pHolder->pData;
        sub_0000000140B3AC60()->Free(pData);
        pHolder->pData = nullptr;
    }
    RefCount_1412C24A0* pRep = pHolder->pRep;
    if (pRep)
    {
        if (_InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
            pRep->DeleteThis();
    }
}
