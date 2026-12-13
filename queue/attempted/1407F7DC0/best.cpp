extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefObject_1407F7DC0
{
    virtual void Slot0();
    virtual void Destroy();                 // slot 1 (+0x08)
    long nRefCount;                         // 0x08
};

struct RefArray_1407F7DC0
{
    RefObject_1407F7DC0** pData;            // 0x00
    int nCount;                             // 0x08
};

// Drops one reference from every entry of the array, then empties it.
// 0x00000001407F7DC0
void sub_00000001407F7DC0(RefArray_1407F7DC0* pThis)
{
    RefObject_1407F7DC0** pEnd = pThis->pData + pThis->nCount;
    for (int i = -pThis->nCount; i < 0; ++i)
    {
        RefObject_1407F7DC0* pObject = pEnd[i];
        if (pObject && _InterlockedExchangeAdd(&pObject->nRefCount, -1) == 1)
            pObject->Destroy();
    }
    pThis->nCount = 0;
}
