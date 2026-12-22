
extern "C" long _InterlockedExchangeAdd(volatile long* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCount_0000000140C3BB30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct Object_0000000140C3BB30
{
    void* pShared;
    RefCount_0000000140C3BB30* pRep;
    char pad10[0x10];
    void* pData;
    char padCount[0x8];
    long long nCapacity;
    char pad38[0x18];
    volatile bool bActive;   // 0x50
};

// Destructor: clears the flag, frees the owned buffer at +0x20, then drops the shared reference at +0x00.
// 0x0000000140C3BB30
void sub_0000000140C3BB30(Object_0000000140C3BB30* pThis)
{
    pThis->bActive = false;
    _ReadWriteBarrier();
    if (pThis->nCapacity >= 0)
    {
        void* pMemory = pThis->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    RefCount_0000000140C3BB30* pRep = pThis->pRep;
    if (pRep)
    {
        if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRep->DeleteThis();
        }
    }
}
