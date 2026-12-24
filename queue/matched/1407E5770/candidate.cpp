extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_1407E5770
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();      // 0x10
    virtual void DeleteThis();   // 0x18
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

extern const char g_000000014166CC78[];   // 0x000000014166CC78
struct sub_00000001409198E0Strc;
void sub_00000001409198E0(sub_00000001409198E0Strc* p);   // 0x00000001409198E0

struct Object_1407E5770
{
    const void* pVtbl;               // 0x00
    void* pShared;                   // 0x08
    RefCount_1407E5770* pRep;        // 0x10
    void* pHandle;                   // 0x18
};

// Destructor: releases the handle, then drops the shared reference.
// 0x00000001407E5770
void sub_00000001407E5770(Object_1407E5770* pObject)
{
    pObject->pVtbl = g_000000014166CC78;
    if (pObject->pHandle)
        sub_00000001409198E0((sub_00000001409198E0Strc*)pObject->pHandle);
    RefCount_1407E5770* pRep = pObject->pRep;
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
