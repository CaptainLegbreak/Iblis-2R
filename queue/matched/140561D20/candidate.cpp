extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_140561D20
{
    void** pVtbl;
    volatile long nUses;    // 0x08
    long nWeaks;            // 0x0C
};

inline bool IncrementIfNonZero_140561D20(RefCount_140561D20* pRep)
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
struct Handle_140561D20
{
    void* pObject;                  // 0x00
    RefCount_140561D20* pRep;       // 0x08

    Handle_140561D20(const Handle_140561D20& tOther)
    {
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        if (pRep && !IncrementIfNonZero_140561D20(pRep))
            pObject = nullptr;
    }
};

struct Pair_140561D20
{
    Handle_140561D20 tFirst;        // 0x00
    Handle_140561D20 tSecond;       // 0x10
};

struct Owner_140561D20
{
    void* pVtbl;
    Pair_140561D20 tPair;           // 0x08
};

void sub_00000001405500C0(Handle_140561D20 tFirst, Handle_140561D20* pSecond);   // 0x00000001405500C0
struct Object_00000001404DCC80;
void sub_00000001404DCC80(Object_00000001404DCC80* pObject);   // 0x00000001404DCC80

// 0x0000000140561D20
bool sub_0000000140561D20(Owner_140561D20* pThis)
{
    Pair_140561D20 tPair = pThis->tPair;
    sub_00000001405500C0(tPair.tFirst, &tPair.tSecond);
    sub_00000001404DCC80(reinterpret_cast<Object_00000001404DCC80*>(&tPair));
    return true;
}
