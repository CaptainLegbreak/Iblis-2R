extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
extern "C" long _InterlockedDecrement(long volatile* Addend);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedDecrement)

struct RefCount_00000001412D3D00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};


struct Shared_00000001412D3D00
{
    void* pObject;                      // 0x00
    RefCount_00000001412D3D00* pRep;    // 0x08
};

struct Owner_00000001412D3D00
{
    char unk0x00[0x10];
    Shared_00000001412D3D00 tShared;    // 0x10
};

void* sub_00000001412959D0(void* pObject);   // 0x00000001412959D0
void sub_0000000141299850(void* pContext, void** ppObject);   // 0x0000000141299850

// Tells the global registry about the item, then drops the shared reference.
// 0x00000001412D3D00
void sub_00000001412D3D00(Owner_00000001412D3D00* pThis)
{
    Shared_00000001412D3D00* pShared = &pThis->tShared;
    void* pRegistry = sub_00000001412959D0(pThis);
    sub_0000000141299850(pRegistry, reinterpret_cast<void**>(pShared));
    RefCount_00000001412D3D00* pRep = pShared->pRep;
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
