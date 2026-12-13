extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct RefCounted_1405A26B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Release();
    int nUnused;
    long nRefs;
};

struct Inner_1405A26B0
{
    void* pData[0xB];
};

void sub_0000000140088E90(Inner_1405A26B0* pDst, Inner_1405A26B0* pSrc); // 0x0000000140088E90

struct Holder_1405A26B0
{
    int nValue;
    Inner_1405A26B0 inner;
    void* pObject;
    RefCounted_1405A26B0* pRef;
};

// 0x00000001405A26B0
Holder_1405A26B0* sub_00000001405A26B0(Holder_1405A26B0* pThis, Holder_1405A26B0* pOther)
{
    pThis->nValue = pOther->nValue;
    sub_0000000140088E90(&pThis->inner, &pOther->inner);
    RefCounted_1405A26B0* pRef = pOther->pRef;
    void* pObject = pOther->pObject;
    pOther->pRef = nullptr;
    RefCounted_1405A26B0* pOld = pThis->pRef;
    pThis->pObject = pObject;
    pThis->pRef = pRef;
    if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
        pOld->Release();
    return pThis;
}
