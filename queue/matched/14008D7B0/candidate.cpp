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

struct SharedPointer_14008D7B0
{
    SharedObject* pShared;
};

// 0x000000014008D7B0
void sub_000000014008D7B0(SharedPointer_14008D7B0* pPointer)
{
    SharedObject* pShared = pPointer->pShared;
    if (pShared)
    {
        if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pShared);
        }
        pPointer->pShared = 0;
    }
}
