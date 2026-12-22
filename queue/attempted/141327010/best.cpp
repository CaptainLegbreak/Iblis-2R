extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_141327010
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct SharedPtr_141327010
{
    void* pObject;                  // 0x00
    RefCount_141327010* pRep;       // 0x08
};

struct Context_141327010
{
    void* p00;
    char aFirst[0x28];      // 0x08
    char aSecond[0x78];     // 0x30
    int nMode;              // 0xA8
    char padAC[0xCD];
    bool bFlag;             // 0x179
};

struct Owner_141327010
{
    void* p00;
    Context_141327010* pContext;        // 0x08
    RefCount_141327010* pSelfRep;       // 0x10
    SharedPtr_141327010* pResult;       // 0x18
};

struct Target_141327010
{
    void sub_0000000141323940(void* pFirst, void* pSecond, bool bFlag, int nMode, SharedPtr_141327010* pResult);   // 0x0000000141323940
};

// 0x0000000141327010
void sub_0000000141327010(Owner_141327010* pThis, Target_141327010* pTarget)
{
    if (pThis->pSelfRep && pThis->pSelfRep->nUses == 1)
        return;
    SharedPtr_141327010* pResult = pThis->pResult;
    RefCount_141327010* pRep = pResult->pRep;
    pResult->pObject = nullptr;
    pResult->pRep = nullptr;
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
    SharedPtr_141327010* pOut = pThis->pResult;
    Context_141327010* pContext = pThis->pContext;
    pTarget->sub_0000000141323940(pContext->aFirst, pContext->aSecond, pContext->bFlag, pContext->nMode, pOut);
}
