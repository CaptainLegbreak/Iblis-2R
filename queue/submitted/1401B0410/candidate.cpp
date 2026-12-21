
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

struct RefCount_00000001401B0410
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Object_00000001401B0410

{

    void* pShared;

    RefCount_00000001401B0410* pRep;

    char pad10[0x18];

    void* pData;

    char padCount[0x8];

    long long nCapacity;

};

// Destructor: frees the owned buffer at +0x18, then drops the shared reference at +0x00.
// 0x00000001401B0410
void sub_00000001401B0410(Object_00000001401B0410* pThis)
{
    if (pThis->nCapacity >= 0)
    {
        void* pMemory = pThis->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    RefCount_00000001401B0410* pRep = pThis->pRep;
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
