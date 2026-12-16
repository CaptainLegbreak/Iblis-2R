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

struct SharedPointer_14008DB50
{
    SharedObject* pShared;
};

// Assigns a reference-counted pointer: drops the current object's reference (destroying it and returning it to the
// pool allocator on the last one), then takes a reference to the new object.
// 0x000000014008DB50
void sub_000000014008DB50(SharedPointer_14008DB50* pPointer, SharedObject* pNew)
{
    SharedObject* pShared = pPointer->pShared;
    if (pNew == pShared)
        return;

    if (pShared)
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pShared);
        }
    }
    pPointer->pShared = pNew;
    if (pNew)
        _InterlockedExchangeAdd16(&pNew->nRefs, 1);
}
