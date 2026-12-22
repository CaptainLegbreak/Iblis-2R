// Move constructor of a pair of references: takes over the first one, and copies the second one, which is dropped
// when its object has already expired.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_1405BEB00
{
    void** pVtbl;
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C

    bool AddRefNotZero()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

struct WeakRef_1405BEB00
{
    void* pObject;                  // 0x00
    RefCount_1405BEB00* pRep;       // 0x08

    WeakRef_1405BEB00(WeakRef_1405BEB00&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
};

struct SharedRef_1405BEB00
{
    void* pObject;                  // 0x00
    RefCount_1405BEB00* pRep;       // 0x08

    SharedRef_1405BEB00(const SharedRef_1405BEB00& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep && !pRep->AddRefNotZero())
            pObject = nullptr;
    }
};

struct Handle_1405BEB00
{
    WeakRef_1405BEB00 tWeak;        // 0x00
    SharedRef_1405BEB00 tShared;    // 0x10
    int nValue;                     // 0x20

    Handle_1405BEB00(Handle_1405BEB00&& tOther);
};

// 0x00000001405BEB00
Handle_1405BEB00::Handle_1405BEB00(Handle_1405BEB00&& tOther)
    : tWeak((WeakRef_1405BEB00&&)tOther.tWeak), tShared(tOther.tShared), nValue(tOther.nValue)
{
}
