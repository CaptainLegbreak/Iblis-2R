extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_1405D08D0
{
    void** pVtbl;
    volatile long nUses;    // 0x08
    long nWeaks;            // 0x0C
};

inline bool IncrementIfNonZero_1405D08D0(RefCount_1405D08D0* pRep)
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

// A reference made strong on copy: the object pointer is cleared when the count is already zero.
struct Handle_1405D08D0
{
    void* pObject;                  // 0x00
    RefCount_1405D08D0* pRep;       // 0x08

    Handle_1405D08D0(const Handle_1405D08D0& tOther)
    {
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        if (pRep && !IncrementIfNonZero_1405D08D0(pRep))
            pObject = nullptr;
    }
};

struct Pair_1405D08D0
{
    Handle_1405D08D0 tFirst;        // 0x00
    Handle_1405D08D0 tSecond;       // 0x10
};

struct Owner_1405D08D0
{
    void* pVtbl;
    Pair_1405D08D0 tPair;           // 0x08
};

void sub_00000001405BEB60(Handle_1405D08D0 tFirst, Handle_1405D08D0* pSecond);   // 0x00000001405BEB60
struct Object_000000014054B4E0;
void sub_000000014054B4E0(Object_000000014054B4E0* pObject);   // 0x000000014054B4E0

// 0x00000001405D08D0
bool sub_00000001405D08D0(Owner_1405D08D0* pThis)
{
    Pair_1405D08D0 tPair = pThis->tPair;
    sub_00000001405BEB60(tPair.tFirst, &tPair.tSecond);
    sub_000000014054B4E0(reinterpret_cast<Object_000000014054B4E0*>(&tPair));
    return true;
}
