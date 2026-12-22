extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_141326C60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct SharedPtr_141326C60
{
    void* pObject;                  // 0x00
    RefCount_141326C60* pRep;       // 0x08
};

struct Context_141326C60
{
    void* p00;
    char aFirst[0x28];      // 0x08
    char aSecond[0x78];     // 0x30
    int nMode;              // 0xA8
    char padAC[0xD4];
    void* pExtra;           // 0x180
};

struct Owner_141326C60
{
    void* p00;
    Context_141326C60* pContext;        // 0x08
    RefCount_141326C60* pSelfRep;       // 0x10
    SharedPtr_141326C60* pResult;       // 0x18
};

struct Target_141326C60
{
    void sub_0000000141324320(void* pFirst, void* pSecond, void* pExtra, int nMode, SharedPtr_141326C60* pResult);   // 0x0000000141324320
};

// 0x0000000141326C60
void sub_0000000141326C60(Owner_141326C60* pThis, Target_141326C60* pTarget)
{
    if (pThis->pSelfRep && pThis->pSelfRep->nUses == 1)
        return;
    SharedPtr_141326C60* pResult = pThis->pResult;
    RefCount_141326C60* pRep = pResult->pRep;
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
    SharedPtr_141326C60* pOut = pThis->pResult;
    Context_141326C60* pContext = pThis->pContext;
    pTarget->sub_0000000141324320(pContext->aFirst, pContext->aSecond, pContext->pExtra, pContext->nMode, pOut);
}
