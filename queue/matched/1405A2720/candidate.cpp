extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd16)
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedDecrement)

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
    char pad08[0x20];
    short volatile nRefs;          // +0x28
};

struct PoolAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Pools
{
    char pad000[0x1A8];
    PoolAllocator tAllocator;      // +0x1A8
};

Pools* sub_00000001407C14D0();   // 0x00000001407C14D0

struct RefCount_1405A2720
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;           // +0x08
    long volatile nWeaks;          // +0x0C
};

struct Owner_1405A2720
{
    char pad00[0x28];
    RefCount_1405A2720* pRefCount; // +0x28
    SharedObject* pShared;         // +0x30
};

// 0x00000001405A2720
void sub_00000001405A2720(Owner_1405A2720* pThis)
{
    SharedObject* pShared = pThis->pShared;
    if (pShared)
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pShared);
        }
    }

    RefCount_1405A2720* pRefCount = pThis->pRefCount;
    if (pRefCount)
    {
        if (_InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            pRefCount->Destroy();
            auto value = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
            if (!(value - 1))
                pRefCount->DeleteThis();
        }
    }
}
