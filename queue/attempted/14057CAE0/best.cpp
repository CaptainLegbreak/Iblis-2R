#include <utility>

struct Inner_1405A26B0;
void Payload_1402A5F60(Inner_1405A26B0* pDst, Inner_1405A26B0* pSrc);   // 0x0000000140088E90

struct RefCount_14057CAE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

// An optional bool whose move-assignment is written out (not trivial).
struct OptionalBool_14057CAE0
{
    bool bValue;                    // 0x00
    bool bHas;                      // 0x01

    void Construct(bool bNew)
    {
        bValue = bNew;
        bHas = true;
    }

    void Reset()
    {
        if (bHas)
            bHas = false;
    }

    OptionalBool_14057CAE0& operator=(OptionalBool_14057CAE0&& tOther)
    {
        if (tOther.bHas)
        {
            if (bHas)
                bValue = tOther.bValue;
            else
                Construct(tOther.bValue);
        }
        else
        {
            Reset();
        }
        return *this;
    }
};

// A weak reference.
struct WeakPtr_14057CAE0
{
    void* pObject;                  // 0x00
    RefCount_14057CAE0* pRep;       // 0x08

    WeakPtr_14057CAE0& operator=(WeakPtr_14057CAE0&& tOther)
    {
        RefCount_14057CAE0* pOtherRep = tOther.pRep;
        void* pOtherObject = tOther.pObject;
        tOther.pRep = nullptr;
        RefCount_14057CAE0* pOld = pRep;
        pObject = pOtherObject;
        pRep = pOtherRep;
        if (pOld && _InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
            pOld->DeleteThis();
        return *this;
    }
};

struct Object_14057CAE0
{
    int nFirst;                             // 0x00
    int nPad04;
    char tFirst[0x58];                      // 0x08
    int nSecond;                            // 0x60
    int nPad64;
    char tSecond[0x58];                     // 0x68
    bool bFlag;                             // 0xC0
    OptionalBool_14057CAE0 tChoice;         // 0xC1
    char aPadC3[0x05];
    WeakPtr_14057CAE0 tOwner;               // 0xC8
};

// Move-assigns the object.
// 0x000000014057CAE0
Object_14057CAE0* sub_000000014057CAE0(Object_14057CAE0* pThis, Object_14057CAE0* pFrom)
{
    pThis->nFirst = pFrom->nFirst;
    Payload_1402A5F60((Inner_1405A26B0*)pThis->tFirst, (Inner_1405A26B0*)pFrom->tFirst);
    pThis->nSecond = pFrom->nSecond;
    Payload_1402A5F60((Inner_1405A26B0*)pThis->tSecond, (Inner_1405A26B0*)pFrom->tSecond);
    pThis->bFlag = pFrom->bFlag;
    pThis->tChoice = std::move(pFrom->tChoice);
    pThis->tOwner = std::move(pFrom->tOwner);
    return pThis;
}
