extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
extern "C" long _InterlockedDecrement(long volatile* Addend);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedDecrement)

struct RefCount_000000014131F210
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};


struct Owner_000000014131F210
{
    void* p00;
    RefCount_000000014131F210* pRep;    // 0x08
};

void* sub_000000014131BF80(void* pObject);   // 0x000000014131BF80
void sub_000000014131FE00(void* pContext, void** ppObject);   // 0x000000014131FE00

// Tells the global registry about the item, then drops the shared reference.
// 0x000000014131F210
void sub_000000014131F210(Owner_000000014131F210* pThis)
{
    void* pRegistry = sub_000000014131BF80(pThis);
    sub_000000014131FE00(pRegistry, reinterpret_cast<void**>(pThis));
    RefCount_000000014131F210* pRep = pThis->pRep;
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
