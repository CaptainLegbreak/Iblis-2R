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

struct SharedPointer_00000001406DAFE0
{
    SharedObject* pShared;         // +0x00
};

// 0x00000001406DAFE0
SharedPointer_00000001406DAFE0* sub_00000001406DAFE0(SharedPointer_00000001406DAFE0* pThis, const SharedPointer_00000001406DAFE0* pOther)
{
    SharedObject* pNew = pOther->pShared;
    SharedObject* pOld = pThis->pShared;
    if (pNew != pOld)
    {
        if (pOld && _InterlockedExchangeAdd16(&pOld->nRefs, -1) == 1)
        {
            pOld->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(pOld);
        }
        pThis->pShared = pNew;
        if (pNew)
            _InterlockedExchangeAdd16(&pNew->nRefs, 1);
    }
    return pThis;
}
