#include <intrin.h>
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_1405E20E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

inline bool IncrementIfNonZero_1405E20E0(RefCount_1405E20E0* pRep)
{
    long nCount = pRep->nUses;
    while (nCount != 0)
    {
        long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}

inline void Release_1405E20E0(RefCount_1405E20E0* pRep)
{
    if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
    {
        pRep->Destroy();
        if (_InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
            pRep->DeleteThis();
    }
}

// A shared reference: the object and its control block.
struct Ref_1405E20E0
{
    void* pObject;                          // 0x00
    RefCount_1405E20E0* pRep;               // 0x08

    Ref_1405E20E0() : pObject(nullptr), pRep(nullptr) {}
    ~Ref_1405E20E0()
    {
        RefCount_1405E20E0* pCount = pRep;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct Source_1405E20E0
{
    virtual bool Find(Ref_1405E20E0* pResult, int nKind);
};

// Asks the source for its kind-6 reference and stores a strong copy of it in pResult (empty when the object has
// already gone). Returns what the source returned.
// 0x00000001405E20E0
bool sub_00000001405E20E0(Source_1405E20E0* pSource, Ref_1405E20E0* pResult)
{
    Ref_1405E20E0 tFound;
    bool bFound = pSource->Find(&tFound, 6);
    void* pObject = tFound.pObject;
    RefCount_1405E20E0* pRep = tFound.pRep;
    if (pRep && !IncrementIfNonZero_1405E20E0(pRep))
        pObject = nullptr;
    pResult->pObject = pObject;
    RefCount_1405E20E0*& rRep = pResult->pRep;
    RefCount_1405E20E0* pOld = rRep;
    pResult->pRep = pRep;
    Release_1405E20E0(pOld);
    return bFound;
}
