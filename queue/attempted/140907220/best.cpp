// 0x0000000140907220  removes an entry from an unordered array of weak references by moving the last entry into its
// slot (the slot's old weak reference is released) and then destroying and dropping the last entry.

extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140907220
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Entry_140907220
{
    void* pObject;                      // 0x00
    RefCount_140907220* pRep;           // 0x08, weak reference
    bool bFlag;                         // 0x10
};

struct Owner_140907220
{
    char aUnk00[0x38];
    Entry_140907220* pBegin;            // 0x38
    Entry_140907220* pEnd;              // 0x40
};

// 0x0000000140907220
void sub_0000000140907220(Owner_140907220* pOwner, unsigned long long nIndex)
{
    Entry_140907220* pLast = pOwner->pEnd - 1;
    RefCount_140907220* pMoved = pLast->pRep;
    pLast->pRep = nullptr;
    Entry_140907220* pSlot = &pOwner->pBegin[nIndex];
    RefCount_140907220* pOld = pSlot->pRep;
    bool bFlag = pLast->bFlag;
    pSlot->pObject = pLast->pObject;
    pSlot->pRep = pMoved;
    if (pOld && _InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
        pOld->DeleteThis();
    pSlot->bFlag = bFlag;
    RefCount_140907220* pRep = pOwner->pEnd[-1].pRep;
    if (pRep)
    {
        long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
    --pOwner->pEnd;
}
