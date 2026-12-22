extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
extern "C" long _InterlockedDecrement(long volatile* pTarget);
#pragma intrinsic(_InterlockedDecrement)
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_14057DAC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C

    long DecWeak()
    {
        long nOld = _InterlockedExchangeAdd(&nWeaks, -1);
        return nOld - 1;
    }
};

struct Quad_14057DAC0
{
    int a[4];
};

struct Entry_14057DAC0
{
    void* p00;                              // 0x00
    void* pObject;                          // 0x08
    RefCount_14057DAC0* pRep;               // 0x10, weak reference
    double f18;                             // 0x18
    int n20;                                // 0x20
    Quad_14057DAC0 t24;                     // 0x24

    Entry_14057DAC0(Entry_14057DAC0&& tOther)
    {
        p00 = tOther.p00;
        pObject = tOther.pObject;
        RefCount_14057DAC0* pOtherRep = tOther.pRep;
        tOther.pRep = 0;
        f18 = tOther.f18;
        t24 = tOther.t24;
        pRep = pOtherRep;
        n20 = tOther.n20;
    }
    ~Entry_14057DAC0()
    {
        if (pRep && pRep->DecWeak() == 0)
            pRep->DeleteThis();
    }
    Entry_14057DAC0& operator=(Entry_14057DAC0&& tOther);   // 0x000000014057DAC0
};

struct Owner_140577E80
{
    char aUnk00[0x38];
    Entry_14057DAC0* pFirst;                // 0x38
    Entry_14057DAC0* pLast;                 // 0x40
};

// Removes an entry by moving the last one into its place and dropping the last.
// 0x0000000140577E80
void sub_0000000140577E80(Owner_140577E80* pThis, unsigned long long nIndex)
{
    Entry_14057DAC0 tTemp(static_cast<Entry_14057DAC0&&>(pThis->pLast[-1]));
    pThis->pFirst[nIndex] = static_cast<Entry_14057DAC0&&>(tTemp);
    RefCount_14057DAC0* pRep = pThis->pLast[-1].pRep;
    if (pRep && _InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
        pRep->DeleteThis();
    --pThis->pLast;
}
