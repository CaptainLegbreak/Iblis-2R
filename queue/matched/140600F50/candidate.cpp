extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef unsigned long long uint64_t;
struct RefCount_14091E6E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};
// A shared pointer filled in by the lookup.
struct Handle_14091E6E0
{
    void* pObject;                          // 0x00
    RefCount_14091E6E0* pRep;               // 0x08

    Handle_14091E6E0() : pObject(nullptr), pRep(nullptr) {}
    void Release(RefCount_14091E6E0* pHeld)
    {
        if (pHeld)
        {
            if (_InterlockedExchangeAdd(&pHeld->nUses, -1) == 1)
            {
                RefCount_14091E6E0* pLocal = pRep;
                pLocal->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pLocal->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pRep->DeleteThis();
            }
        }
    }
};
struct Weak_140600F50
{
    void* pObject;                          // 0x00
    RefCount_14091E6E0* pRep;               // 0x08

    void Assign(const Handle_14091E6E0& tOther)
    {
        RefCount_14091E6E0* pNew = tOther.pRep;
        if (pNew)
        {
            _InterlockedExchangeAdd(&pNew->nWeaks, 1);
            pNew = tOther.pRep;
        }
        RefCount_14091E6E0* pOld = pRep;
        pObject = tOther.pObject;
        pRep = pNew;
        if (pOld && _InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
            pOld->DeleteThis();
    }
};
struct Owner_14091E6E0;
void sub_000000014091E6E0(Owner_14091E6E0* pThis, uint64_t nKey, Handle_14091E6E0* pResult);   // 0x000000014091E6E0
// iblis: differs the prototype of its definition; another caller uses untyped pointers
void sub_00000001409557F0(void* pWorld, void* pPosition, float fRadius);   // 0x00000001409557F0
struct Owner_140904AA0
{
    void Add(const int& nKey);   // 0x0000000140904AA0
};

struct Link_140600F50
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    unsigned int nKey;                      // 0x08
    char aUnknown0C[0x40 - 0x0C];
    Weak_140600F50 tTarget;                 // 0x40
};

// Looks the link's target up and remembers it; when it is there, moves both sides to it.
// 0x0000000140600F50
void sub_0000000140600F50(Link_140600F50* pLink, void** ppWorld, void* pBody, Owner_14091E6E0** ppOwner)
{
    Handle_14091E6E0 tFound;
    sub_000000014091E6E0(*ppOwner, pLink->nKey, &tFound);
    pLink->tTarget.Assign(tFound);
    RefCount_14091E6E0* pHeld = tFound.pRep;
    if (tFound.pObject)
    {
        sub_00000001409557F0(*ppWorld, &pLink->n04, 0.0f);
        ((Owner_140904AA0*)pBody)->Add(*(const int*)(&pLink->n04));
    }
    tFound.Release(pHeld);
}
