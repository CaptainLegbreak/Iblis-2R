// Drops the shared reference held at +0x10 (std::shared_ptr control block: dispose on the last use, destroy on the
// last weak reference), then destroys the object held at +0x00 when there is one.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCountBase_14090CA40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;   // 0x08
    long volatile nWeaks;   // 0x0C
};
struct Object_14090CA40
{
    void* pOwned;   // 0x00
    void* unk0x08;
    RefCountBase_14090CA40* pRep;   // 0x10
};
void sub_000000014090D6F0(void* pOwned);   // 0x000000014090D6F0
// iblis: differs it destroys the object passed in rcx, which the units declaring it void() leave out

// 0x000000014090CA40
void sub_000000014090CA40(Object_14090CA40* pThis)
{
    RefCountBase_14090CA40* pRep = pThis->pRep;
    if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
    {
        pRep->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
    if (pThis->pOwned)
    {
        sub_000000014090D6F0(pThis->pOwned);
    }
}
