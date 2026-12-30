// iblis: std:c++17
#include <atomic>
#include <utility>

struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct RefCount_14050E0D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    std::atomic<int> nWeaks;   // 0x0C
};


// A bool that may be missing. Assigning takes the other one into a temporary first.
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

    OptionalBool_14050E0D0() : bHas(false) {}
    OptionalBool_14050E0D0(OptionalBool_14050E0D0&& t) : bHas(false)
    {
        bHas = t.bHas;
        if (t.bHas)
            bValue = t.bValue;
    }
    OptionalBool_14050E0D0& Take(OptionalBool_14050E0D0&& tOther)
    {
        if (tOther.bHas && bHas)
            bValue = tOther.bValue;
        else if (tOther.bHas)
            Construct(tOther.bValue);
        else
            Reset();
        return *this;
    }
    OptionalBool_14050E0D0& operator=(OptionalBool_14050E0D0&& tOther)
    {
        OptionalBool_14050E0D0 t(static_cast<OptionalBool_14050E0D0&&>(tOther));
        return Take(static_cast<OptionalBool_14050E0D0&&>(t));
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
        if (pOld && pOld->nWeaks-- == 1)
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
    ((String_14007A040*)pThis->tFirst)->MoveFrom(*(String_14007A040*)pFrom->tFirst);
    pThis->nSecond = pFrom->nSecond;
    ((String_14007A040*)pThis->tSecond)->MoveFrom(*(String_14007A040*)pFrom->tSecond);
    pThis->bFlag = pFrom->bFlag;
    pThis->tChoice = std::move(pFrom->tChoice);
    pThis->tOwner = std::move(pFrom->tOwner);
    return pThis;
}
