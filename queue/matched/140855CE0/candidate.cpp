extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140855CE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();      // 0x10
    virtual void DeleteThis();   // 0x18
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

extern const char g_0000000141759DD8[];   // 0x0000000141759DD8
struct sub_000000014098C480Strc;
void sub_000000014098C480(sub_000000014098C480Strc* p);   // 0x000000014098C480

struct Object_140855CE0
{
    const void* pVtbl;               // 0x00
    void* pShared;                   // 0x08
    RefCount_140855CE0* pRep;        // 0x10
    void* pHandle;                   // 0x18
};

// Destructor: releases the handle, then drops the shared reference.
// 0x0000000140855CE0
void sub_0000000140855CE0(Object_140855CE0* pObject)
{
    pObject->pVtbl = g_0000000141759DD8;
    if (pObject->pHandle)
        sub_000000014098C480((sub_000000014098C480Strc*)pObject->pHandle);
    RefCount_140855CE0* pRep = pObject->pRep;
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
