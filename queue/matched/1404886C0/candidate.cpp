extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
extern "C" long _InterlockedDecrement(long volatile* Addend);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedDecrement)

struct RefCount_00000001404886C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Inner_00000001404886C0
{
    void* p00;
    void* p08;
    void* pHandle;   // 0x10
};

struct Owner_00000001404886C0
{
    void* p00;
    void* p08;
    Inner_00000001404886C0* pInner;     // 0x10
    RefCount_00000001404886C0* pRep;    // 0x18
};

void sub_0000000140B87CD0(void* pHandle);   // 0x0000000140B87CD0

// Releases the inner handle, then drops the shared reference.
// 0x00000001404886C0
void sub_00000001404886C0(Owner_00000001404886C0* pThis)
{
    sub_0000000140B87CD0(pThis->pInner->pHandle);
    RefCount_00000001404886C0* pRep = pThis->pRep;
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
