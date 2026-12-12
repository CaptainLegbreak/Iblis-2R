struct IRefCounted_141395600
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Destroy();
    int nUnknown;                           // 0x08
    long volatile nRefs;                    // 0x0C
};

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Ref_141395600
{
    void* pValue;                           // 0x00
    IRefCounted_141395600* pShared;         // 0x08
};

struct Result_141395600
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

// 0x0000000141395600
Result_141395600* sub_0000000141395600(void* pThis, Result_141395600* pResult, void* pA, void* pB, Ref_141395600 ref)
{
    pResult->pFirst = nullptr;
    pResult->pSecond = nullptr;
    if (ref.pShared && _InterlockedExchangeAdd(&ref.pShared->nRefs, -1) == 1)
        ref.pShared->Destroy();
    return pResult;
}
