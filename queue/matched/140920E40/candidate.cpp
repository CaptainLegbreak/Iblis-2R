extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_0000000140847080
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;     // 0x08
    long nWeaks;    // 0x0C
};

struct SharedPtr_140920E40
{
    void* pObject;
    RefCount_0000000140847080* pCount;
};

struct Value_140920E40
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    void* pObject;                          // 0x08
    RefCount_0000000140847080* pCount;      // 0x10
};

// Move assignment: copies the two ints and takes over the other's shared pointer, releasing the old one.
// 0x0000000140920E40
Value_140920E40* sub_0000000140920E40(Value_140920E40* pThis, Value_140920E40* pOther)
{
    pThis->n00 = pOther->n00;
    pThis->n04 = pOther->n04;
    SharedPtr_140920E40 tTemp;
    tTemp.pObject = pOther->pObject;
    tTemp.pCount = pOther->pCount;
    pOther->pObject = 0;
    pOther->pCount = 0;
    void* pOldObject = pThis->pObject;
    pThis->pObject = tTemp.pObject;
    tTemp.pObject = pOldObject;
    RefCount_0000000140847080* pOld = pThis->pCount;
    pThis->pCount = tTemp.pCount;
    tTemp.pCount = pOld;
    pOld = tTemp.pCount;
    if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
    {
        pOld->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pOld->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pOld->DeleteThis();
    }
    return pThis;
}
