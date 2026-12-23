#include <atomic>
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

// Reconstructed game control block: two reserved slots precede destroy/delete.
// Atomic counters retain the observed increment-if-live and acq_rel release behavior.
struct RefCount_14027D6D0
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    std::atomic<long> nUses;                        // 0x08
    std::atomic<long> nWeaks;                       // 0x0C
};

struct Unit_14027D6D0
{
    char pad00[0x90];
    void* pDefault;                             // 0x90
    void* pObject;                              // 0x98
    RefCount_14027D6D0* pRep;                   // 0xA0
};

inline bool IncrementIfNonZero_14027D6D0(RefCount_14027D6D0* pRep)
{
    long nCount;
    do
    {
        nCount = pRep->nUses.load(std::memory_order_relaxed);
        if (nCount == 0)
            return false;
    } while (_InterlockedCompareExchange(reinterpret_cast<volatile long*>(&pRep->nUses), nCount + 1, nCount) != nCount);
    return true;
}

inline void Release_14027D6D0(RefCount_14027D6D0* pRep)
{
    if (pRep->nUses.fetch_sub(1, std::memory_order_acq_rel) == 1)
    {
        pRep->Destroy();
        long nWeaks = pRep->nWeaks.fetch_sub(1, std::memory_order_acq_rel);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
}

struct Ref_14027D6D0
{
    void* pObject;                              // 0x00
    RefCount_14027D6D0* pRep;                   // 0x08

    ~Ref_14027D6D0()
    {
        if (pRep)
            Release_14027D6D0(pRep);
    }
};

struct Unit;

// 0x000000014027D6D0
void* sub_000000014027D6D0(Unit* pUnitArg)
{
    Unit_14027D6D0* pUnit = (Unit_14027D6D0*)pUnitArg;
    Ref_14027D6D0 tRef;
    tRef.pObject = nullptr;
    tRef.pRep = pUnit->pRep;
    if (tRef.pRep)
    {
        if (IncrementIfNonZero_14027D6D0(tRef.pRep))
            tRef.pObject = pUnit->pObject;
        else
            tRef.pRep = nullptr;
    }
    if (tRef.pObject)
        return tRef.pObject;
    return pUnit->pDefault;
}
