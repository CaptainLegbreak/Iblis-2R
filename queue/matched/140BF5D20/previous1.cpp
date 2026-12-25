// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_0000000140BF5D20
{
    void** pVtbl;
    long nUses;
    long nWeaks;
};

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A40E0[];   // 0x00000001416A40E0

struct Callable_0000000140BF5D20
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    RefCount_0000000140BF5D20* pRep_10;
    void* pField_18;
    char bField_20;
};

// 0x0000000140BF5D20
Callable_0000000140BF5D20* sub_0000000140BF5D20(const Callable_0000000140BF5D20* pThis, Callable_0000000140BF5D20* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pField_8 = pThis->pField_8;
    RefCount_0000000140BF5D20* pRep = pThis->pRep_10;
    pWhere->pRep_10 = pRep;
    if (pRep)
        _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    pWhere->pField_18 = pThis->pField_18;
    pWhere->bField_20 = pThis->bField_20;
    pWhere->pVtbl = g_00000001416A40E0;
    return pWhere;
}
