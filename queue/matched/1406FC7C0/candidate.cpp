
#include <intrin.h>

struct RefCount_1406FC7C0
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_1406FC7C0(RefCount_1406FC7C0* pRep)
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

struct String_140548BD0
{
    void* _unk[9];
};

struct StringView_140548BD0;
String_140548BD0* sub_0000000140548BD0(String_140548BD0* pString, const StringView_140548BD0* pSource);   // 0x0000000140548BD0

struct Real_1406FC7C0
{
    double fValue;
};

struct Entry_1406FC7C0
{
    void* pObject;
    RefCount_1406FC7C0* pRep;
    int nField_10;
    long long nField_18;
    int nField_20;
    String_140548BD0 tInner;
    Real_1406FC7C0 tField_70;
    char nField_78;
};

// 0x00000001406FC7C0
Entry_1406FC7C0* sub_00000001406FC7C0(Entry_1406FC7C0* pThis, const Entry_1406FC7C0* pOther)
{
    pThis->pObject = pOther->pObject;
    RefCount_1406FC7C0* pRep = pOther->pRep;
    pThis->pRep = pRep;
    if (pRep && !IncrementIfNonZero_1406FC7C0(pRep))
        pThis->pObject = 0;
    pThis->nField_10 = pOther->nField_10;
    pThis->nField_18 = pOther->nField_18;
    pThis->nField_20 = pOther->nField_20;
    ((void*)sub_0000000140548BD0(&pThis->tInner, (const StringView_140548BD0*)&pOther->tInner));
    pThis->tField_70 = pOther->tField_70;
    pThis->nField_78 = pOther->nField_78;
    return pThis;
}
