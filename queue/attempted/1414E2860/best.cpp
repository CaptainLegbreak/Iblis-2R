// 0x00000001414E2860  when the entry is enabled, locks its weak reference and, if the object is still alive, passes
// the value to the object's handler (slot 4); returns whether the handler ran.

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_1414E2860
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Target_1414E2860
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Handle(float fValue);
};

inline bool IncrementIfNonZero_1414E2860(RefCount_1414E2860* pRep)
{
    long nCount;
    do
    {
        nCount = pRep->nUses;
        if (nCount == 0)
            return false;
    } while (_InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount) != nCount);
    return true;
}

struct Strong_1414E2860
{
    Target_1414E2860* pObject;
    RefCount_1414E2860* pRep;

    ~Strong_1414E2860()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRep->DeleteThis();
        }
    }
};

struct Entry_1414E2860
{
    Target_1414E2860* pObject;          // 0x00
    RefCount_1414E2860* pRep;           // 0x08, weak reference
    bool bEnabled;                      // 0x10
};

// 0x00000001414E2860
bool sub_00000001414E2860(void* pThis, const Entry_1414E2860* pEntry, float fValue)
{
    if (!pEntry->bEnabled)
        return false;
    Strong_1414E2860 tStrong;
    tStrong.pObject = nullptr;
    tStrong.pRep = pEntry->pRep;
    if (tStrong.pRep && IncrementIfNonZero_1414E2860(tStrong.pRep))
        tStrong.pObject = pEntry->pObject;
    else
        tStrong.pRep = nullptr;
    bool bHandled;
    if (tStrong.pObject)
    {
        tStrong.pObject->Handle(fValue);
        bHandled = true;
    }
    else
        bHandled = false;
    return bHandled;
}
