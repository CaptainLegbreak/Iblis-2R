extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
extern "C" long _InterlockedDecrement(long volatile* Addend);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedDecrement)

struct RefCount_000000014135E9A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};


struct Shared_000000014135E9A0
{
    void* pObject;                      // 0x00
    RefCount_000000014135E9A0* pRep;    // 0x08
};

struct Owner_000000014135E9A0
{
    char unk0x00[0x10];
    Shared_000000014135E9A0 tShared;    // 0x10
};

void* sub_000000014131BF80(void* pObject);   // 0x000000014131BF80
void sub_000000014131FE00(void* pContext, void** ppObject);   // 0x000000014131FE00

// Tells the global registry about the item, then drops the shared reference.
// 0x000000014135E9A0
void sub_000000014135E9A0(Owner_000000014135E9A0* pThis)
{
    Shared_000000014135E9A0* pShared = &pThis->tShared;
    void* pRegistry = sub_000000014131BF80(pThis);
    sub_000000014131FE00(pRegistry, reinterpret_cast<void**>(pShared));
    RefCount_000000014135E9A0* pRep = pShared->pRep;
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
