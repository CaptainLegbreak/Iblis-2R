#include <utility>

struct Inner_140533D80;
void Payload_14025E210(Inner_140533D80* pDst, Inner_140533D80* pSrc);   // 0x000000014007A040

struct RefCount_14050E0D0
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
struct OptionalBool_14050E0D0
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

    OptionalBool_14050E0D0& operator=(OptionalBool_14050E0D0&& tOther)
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
struct WeakPtr_14050E0D0
{
    void* pObject;                  // 0x00
    RefCount_14050E0D0* pRep;       // 0x08

    WeakPtr_14050E0D0& operator=(WeakPtr_14050E0D0&& tOther)
    {
        RefCount_14050E0D0* pOtherRep = tOther.pRep;
        void* pOtherObject = tOther.pObject;
        tOther.pRep = nullptr;
        RefCount_14050E0D0* pOld = pRep;
        pObject = pOtherObject;
        pRep = pOtherRep;
        if (pOld && _InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
            pOld->DeleteThis();
        return *this;
    }
};

struct Object_14050E0D0
{
    int nFirst;                             // 0x00
    int nPad04;
    char tFirst[0x58];                      // 0x08
    int nSecond;                            // 0x60
    int nPad64;
    char tSecond[0x58];                     // 0x68
    bool bFlag;                             // 0xC0
    OptionalBool_14050E0D0 tChoice;         // 0xC1
    char aPadC3[0x05];
    WeakPtr_14050E0D0 tOwner;               // 0xC8
};

// Move-assigns the object.
// 0x000000014050E0D0
Object_14050E0D0* sub_000000014050E0D0(Object_14050E0D0* pThis, Object_14050E0D0* pFrom)
{
    pThis->nFirst = pFrom->nFirst;
    Payload_14025E210((Inner_140533D80*)pThis->tFirst, (Inner_140533D80*)pFrom->tFirst);
    pThis->nSecond = pFrom->nSecond;
    Payload_14025E210((Inner_140533D80*)pThis->tSecond, (Inner_140533D80*)pFrom->tSecond);
    pThis->bFlag = pFrom->bFlag;
    pThis->tChoice = std::move(pFrom->tChoice);
    pThis->tOwner = std::move(pFrom->tOwner);
    return pThis;
}
