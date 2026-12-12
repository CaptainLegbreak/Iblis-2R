// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_0000000140C71F40
{
    void** pVtbl;
    long nUses;
    long nWeaks;
};

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417916C0[];   // 0x00000001417916C0

struct Callable_0000000140C71F40
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    RefCount_0000000140C71F40* pRep_10;
    void* pField_18;
    char bField_20;
};

// 0x0000000140C71F40
Callable_0000000140C71F40* sub_0000000140C71F40(const Callable_0000000140C71F40* pThis, Callable_0000000140C71F40* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pField_8 = pThis->pField_8;
    RefCount_0000000140C71F40* pRep = pThis->pRep_10;
    pWhere->pRep_10 = pRep;
    if (pRep)
        _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    pWhere->pField_18 = pThis->pField_18;
    pWhere->bField_20 = pThis->bField_20;
    pWhere->pVtbl = g_00000001417916C0;
    return pWhere;
}
