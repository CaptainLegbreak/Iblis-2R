// Move constructor of a pair of references: takes over the first one, and copies the second one, which is dropped
// when its object has already expired.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_140550060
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

struct WeakRef_140550060
{
    void* pObject;                  // 0x00
    RefCount_140550060* pRep;       // 0x08

    WeakRef_140550060(WeakRef_140550060&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
};

struct SharedRef_140550060
{
    void* pObject;                  // 0x00
    RefCount_140550060* pRep;       // 0x08

    SharedRef_140550060(const SharedRef_140550060& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep && !pRep->AddRefNotZero())
            pObject = nullptr;
    }
};

struct Handle_140550060
{
    WeakRef_140550060 tWeak;        // 0x00
    SharedRef_140550060 tShared;    // 0x10
    int nValue;                     // 0x20

    Handle_140550060(Handle_140550060&& tOther);
};

// 0x0000000140550060
Handle_140550060::Handle_140550060(Handle_140550060&& tOther)
    : tWeak((WeakRef_140550060&&)tOther.tWeak), tShared(tOther.tShared), nValue(tOther.nValue)
{
}
