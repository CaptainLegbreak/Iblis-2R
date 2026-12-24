
#include <intrin.h>

struct RefCount_14068CB90
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_14068CB90(RefCount_14068CB90* pRep)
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

struct String_1404DA380
{
    void* _unk[9];
};

struct StringView_1404DA380;
String_1404DA380* sub_00000001404DA380(String_1404DA380* pString, const StringView_1404DA380* pSource);   // 0x00000001404DA380

struct Real_14068CB90
{
    double fValue;
};

struct Entry_14068CB90
{
    void* pObject;
    RefCount_14068CB90* pRep;
    int nField_10;
    long long nField_18;
    int nField_20;
    String_1404DA380 tInner;
    Real_14068CB90 tField_70;
    char nField_78;
};

// 0x000000014068CB90
Entry_14068CB90* sub_000000014068CB90(Entry_14068CB90* pThis, const Entry_14068CB90* pOther)
{
    pThis->pObject = pOther->pObject;
    RefCount_14068CB90* pRep = pOther->pRep;
    pThis->pRep = pRep;
    if (pRep && !IncrementIfNonZero_14068CB90(pRep))
        pThis->pObject = 0;
    pThis->nField_10 = pOther->nField_10;
    pThis->nField_18 = pOther->nField_18;
    pThis->nField_20 = pOther->nField_20;
    ((void*)sub_00000001404DA380(&pThis->tInner, (const StringView_1404DA380*)&pOther->tInner));
    pThis->tField_70 = pOther->tField_70;
    pThis->nField_78 = pOther->nField_78;
    return pThis;
}
