extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_1404D9940
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct SharedPtr_1404D9940
{
    void* pObject;                          // 0x00
    RefCount_1404D9940* pRep;               // 0x08

    SharedPtr_1404D9940& operator=(SharedPtr_1404D9940&& tOther)
    {
        void* pNewObject = tOther.pObject;
        RefCount_1404D9940* pNewRep = tOther.pRep;
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
        pObject = pNewObject;
        RefCount_1404D9940* pOld = pRep;
        pRep = pNewRep;
        if (pOld)
        {
            if (_InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
            {
                pOld->Destroy();
                if (_InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
                    pOld->DeleteThis();
            }
        }
        return *this;
    }

    ~SharedPtr_1404D9940()
    {
        RefCount_1404D9940* pCount = pRep;
        if (pCount)
        {
            if (_InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
            {
                pCount->Destroy();
                if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
                    pCount->DeleteThis();
            }
        }
    }
};

void sub_00000001404D9940(SharedPtr_1404D9940* pFirst, SharedPtr_1404D9940* pLast);   // 0x00000001404D9940

struct Owner_1408E3010
{
    char pad000[0x168];
    SharedPtr_1404D9940* pItems;            // 0x168
    unsigned long long nCount;              // 0x170

    void Remove(SharedPtr_1404D9940 tItem);
};

// Removes the entry that shares tItem's object (the later ones move down one place), then drops tItem.
// 0x00000001408E3010
void Owner_1408E3010::Remove(SharedPtr_1404D9940 tItem)
{
    SharedPtr_1404D9940* pEnd = pItems + nCount;
    SharedPtr_1404D9940* pFound = pItems;
    for (; pFound != pEnd; ++pFound)
    {
        if (pFound->pObject == tItem.pObject)
            break;
    }
    if (pFound != pEnd)
    {
        SharedPtr_1404D9940* pOut = pFound;
        for (SharedPtr_1404D9940* pNext = pFound + 1; pNext != pEnd; ++pNext, ++pOut)
            *pOut = static_cast<SharedPtr_1404D9940&&>(*pNext);
        sub_00000001404D9940(pOut, pItems + nCount);
        --nCount;
    }
}
