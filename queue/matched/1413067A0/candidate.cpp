struct IRefCounted_1413067A0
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

struct Ref_1413067A0
{
    void* pValue;                           // 0x00
    IRefCounted_1413067A0* pShared;         // 0x08
};

struct Result_1413067A0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

// 0x00000001413067A0
Result_1413067A0* sub_00000001413067A0(void* pThis, Result_1413067A0* pResult, void* pA, void* pB, Ref_1413067A0 ref)
{
    pResult->pFirst = nullptr;
    pResult->pSecond = nullptr;
    if (ref.pShared && _InterlockedExchangeAdd(&ref.pShared->nRefs, -1) == 1)
        ref.pShared->Destroy();
    return pResult;
}
