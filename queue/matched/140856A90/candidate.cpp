extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140856A90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();      // 0x10
    virtual void DeleteThis();   // 0x18
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

extern const char g_000000014175A1F8[];   // 0x000000014175A1F8
struct sub_000000014098C480Strc;
void sub_000000014098C480(sub_000000014098C480Strc* p);   // 0x000000014098C480

struct Object_140856A90
{
    const void* pVtbl;               // 0x00
    void* pShared;                   // 0x08
    RefCount_140856A90* pRep;        // 0x10
    void* pHandle;                   // 0x18
};

// Destructor: releases the handle, then drops the shared reference.
// 0x0000000140856A90
void sub_0000000140856A90(Object_140856A90* pObject)
{
    pObject->pVtbl = g_000000014175A1F8;
    if (pObject->pHandle)
        sub_000000014098C480((sub_000000014098C480Strc*)pObject->pHandle);
    RefCount_140856A90* pRep = pObject->pRep;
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
