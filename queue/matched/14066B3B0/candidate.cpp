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

Pools* sub_0000000140750C80();   // 0x0000000140750C80

struct SharedPointer_000000014066B3B0
{
    SharedObject* pShared;         // +0x00
};

// 0x000000014066B3B0
SharedPointer_000000014066B3B0* sub_000000014066B3B0(SharedPointer_000000014066B3B0* pThis, const SharedPointer_000000014066B3B0* pOther)
{
    SharedObject* pNew = pOther->pShared;
    SharedObject* pOld = pThis->pShared;
    if (pNew != pOld)
    {
        if (pOld && _InterlockedExchangeAdd16(&pOld->nRefs, -1) == 1)
        {
            pOld->Destroy(0);
            sub_0000000140750C80()->tAllocator.Free(pOld);
        }
        pThis->pShared = pNew;
        if (pNew)
            _InterlockedExchangeAdd16(&pNew->nRefs, 1);
    }
    return pThis;
}
