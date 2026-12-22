extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
extern "C" long _InterlockedDecrement(long volatile* Addend);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedDecrement)

struct RefCount_000000014064A2D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};


struct Owner_000000014064A2D0
{
    void* p00;
    RefCount_000000014064A2D0* pRep;    // 0x08
    void* pHandle;                      // 0x10
    bool bOpen;                         // 0x18
};

typedef void (*Close_14064A2D0)(void* pHandle);
extern long long g_00000001415DCA18;   // 0x00000001415DCA18

// Closes the handle when it is open, then drops the shared reference.
// 0x000000014064A2D0
void sub_000000014064A2D0(Owner_000000014064A2D0* pThis)
{
    if (pThis->bOpen)
        reinterpret_cast<Close_14064A2D0>(g_00000001415DCA18)(pThis->pHandle);
    RefCount_000000014064A2D0* pRep = pThis->pRep;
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
