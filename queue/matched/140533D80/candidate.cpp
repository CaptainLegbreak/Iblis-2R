extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct RefCounted_140533D80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Release();
    int nUnused;
    long nRefs;
};

struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
    void* pData[0xB];
};


struct Holder_140533D80
{
    int nValue;
    String_14007A040 inner;
    void* pObject;
    RefCounted_140533D80* pRef;
};

// 0x0000000140533D80
Holder_140533D80* sub_0000000140533D80(Holder_140533D80* pThis, Holder_140533D80* pOther)
{
    pThis->nValue = pOther->nValue;
    (&pThis->inner)->MoveFrom(*(String_14007A040*)(&pOther->inner));
    RefCounted_140533D80* pRef = pOther->pRef;
    void* pObject = pOther->pObject;
    pOther->pRef = nullptr;
    RefCounted_140533D80* pOld = pThis->pRef;
    pThis->pObject = pObject;
    pThis->pRef = pRef;
    if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
        pOld->Release();
    return pThis;
}
