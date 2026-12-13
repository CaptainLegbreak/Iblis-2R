extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140D56D90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();      // 0x10
    virtual void DeleteThis();   // 0x18
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Handle_140D56D90
{
    bool bValid;                 // 0x00
    int nId;                     // 0x04
    void* pObject;               // 0x08
    RefCount_140D56D90* pRep;    // 0x10
};

// Resets the handle to empty and drops its shared reference. Always succeeds.
// 0x0000000140D56D90
bool sub_0000000140D56D90(Handle_140D56D90* pHandle)
{
    RefCount_140D56D90* pRep = pHandle->pRep;
    pHandle->bValid = false;
    pHandle->nId = 0;
    pHandle->pObject = nullptr;
    pHandle->pRep = nullptr;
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
    return true;
}
