extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
extern "C" long _InterlockedDecrement(long volatile* Addend);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedDecrement)

struct RefCount_00000001405DA920
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};


struct Owner_00000001405DA920
{
    void* p00;
    RefCount_00000001405DA920* pRep;    // 0x08
    void* pHandle;                      // 0x10
    bool bOpen;                         // 0x18
};

typedef void (*Close_1405DA920)(void* pHandle);
extern long long g_000000014154EA00;   // 0x000000014154EA00

// Closes the handle when it is open, then drops the shared reference.
// 0x00000001405DA920
void sub_00000001405DA920(Owner_00000001405DA920* pThis)
{
    if (pThis->bOpen)
        reinterpret_cast<Close_1405DA920>(g_000000014154EA00)(pThis->pHandle);
    RefCount_00000001405DA920* pRep = pThis->pRep;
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
