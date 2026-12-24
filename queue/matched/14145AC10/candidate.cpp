extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_14145AC10
{
    void* pVtbl;                // 0x00
    long nUses;                 // 0x08
    long nWeaks;                // 0x0C

    bool IncrefNz()
    {
        long nCount;
        do
        {
            nCount = *(volatile long*)&nUses;
            if (nCount == 0)
                return false;
        } while (_InterlockedCompareExchange(&nUses, nCount + 1, nCount) != nCount);
        return true;
    }
};

struct SharedRef_14145AC10
{
    void* pObject;              // 0x00
    RefCount_14145AC10* pRep;   // 0x08
};

class Owner_14145AC10
{
public:
    char pad00[0xE0];               // 0x00
    void* pObject;                  // 0xE0
    RefCount_14145AC10* pRep;       // 0xE8

    SharedRef_14145AC10 sub_000000014145AC10();
};

// Returns a strong reference to the owned object while it is still alive.
// 0x000000014145AC10
SharedRef_14145AC10 Owner_14145AC10::sub_000000014145AC10()
{
    SharedRef_14145AC10 tResult;
    tResult.pObject = nullptr;
    tResult.pRep = pRep;
    if (tResult.pRep)
    {
        if (tResult.pRep->IncrefNz())
            tResult.pObject = pObject;
        else
            tResult.pRep = nullptr;
    }
    return tResult;
}
