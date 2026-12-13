extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_14057A7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Entry_14057A7B0
{
    char pad00[0x50];
    RefCount_14057A7B0* pRep;       // 0x50 (weak reference)
    char pad58[0x60 - 0x58];
};

struct Owner_14057A7B0
{
    char pad00[0x38];
    Entry_14057A7B0* pBegin;        // 0x38
    Entry_14057A7B0* pEnd;          // 0x40
};

// Drops the weak reference of every entry, then empties the array.
// 0x000000014057A7B0
void sub_000000014057A7B0(Owner_14057A7B0* pThis)
{
    Entry_14057A7B0* pEnd = pThis->pEnd;
    for (Entry_14057A7B0* pEntry = pThis->pBegin; pEntry != pEnd; ++pEntry)
    {
        RefCount_14057A7B0* pRep = pEntry->pRep;
        if (pRep && _InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
            pRep->DeleteThis();
    }
    pThis->pEnd = pThis->pBegin;
}
