// Assigns a handle from another: takes a strong reference when the target is still alive (the object is left null
// otherwise), then releases the reference the handle held before.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

struct RefCount_14090FB40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C

    bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

struct Handle_14090FB40
{
    void* pObject;      // 0x00
    void* pControl;     // 0x08
    Handle_14090FB40& operator=(const Handle_14090FB40& tOther);
};

// 0x00000001401ADFB0
Handle_14090FB40& Handle_14090FB40::operator=(const Handle_14090FB40& tOther)
{
    RefCount_14090FB40* pRep = (RefCount_14090FB40*)tOther.pControl;
    void* pObj = tOther.pObject;
    if (pRep && !pRep->IncrefNz())
        pObj = nullptr;
    pObject = pObj;
    RefCount_14090FB40* pOld = (RefCount_14090FB40*)pControl;
    pControl = pRep;
    if (pOld)
    {
        if (_InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
        {
            pOld->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pOld->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pOld->DeleteThis();
        }
    }
    return *this;
}
