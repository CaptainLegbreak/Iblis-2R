extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
extern "C" long _InterlockedDecrement(long volatile* Addend);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedDecrement)

struct RefCount_0000000141298C60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};


struct Owner_0000000141298C60
{
    void* p00;
    RefCount_0000000141298C60* pRep;    // 0x08
};

void* sub_00000001412959D0(void* pObject);   // 0x00000001412959D0
void sub_0000000141299850(void* pContext, void** ppObject);   // 0x0000000141299850

// Tells the global registry about the item, then drops the shared reference.
// 0x0000000141298C60
void sub_0000000141298C60(Owner_0000000141298C60* pThis)
{
    void* pRegistry = sub_00000001412959D0(pThis);
    sub_0000000141299850(pRegistry, reinterpret_cast<void**>(pThis));
    RefCount_0000000141298C60* pRep = pThis->pRep;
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
