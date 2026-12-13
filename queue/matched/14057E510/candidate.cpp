// Move-assigns a reference-counted pointer: drops the current object's reference (destroying it and returning it to
// the pool allocator on the last one), takes the other's pointer and clears the other.
extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
#pragma intrinsic(_InterlockedExchangeAdd16)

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

struct SharedPointer_14057E510
{
    SharedObject* pShared;         // +0x00
};

// 0x000000014057E510
SharedPointer_14057E510* sub_000000014057E510(SharedPointer_14057E510* pThis, SharedPointer_14057E510* pOther)
{
    SharedObject* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        sub_00000001407C14D0()->tAllocator.Free(pShared);
    }

    pThis->pShared = pOther->pShared;
    pOther->pShared = nullptr;
    return pThis;
}
