extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_1414E9240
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

struct SharedRef_1414E9240
{
    void* pObject;              // 0x00
    RefCount_1414E9240* pRep;   // 0x08
};

class Owner_1414E9240
{
public:
    char pad00[0xE0];               // 0x00
    void* pObject;                  // 0xE0
    RefCount_1414E9240* pRep;       // 0xE8

    SharedRef_1414E9240 sub_00000001414E9240();
};

// Returns a strong reference to the owned object while it is still alive.
// 0x00000001414E9240
SharedRef_1414E9240 Owner_1414E9240::sub_00000001414E9240()
{
    SharedRef_1414E9240 tResult;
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
