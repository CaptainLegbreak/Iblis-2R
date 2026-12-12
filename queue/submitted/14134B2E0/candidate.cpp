// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_000000014134B2E0
{
    void** pVtbl;
    long nUses;
    long nWeaks;
};

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417F9F58[];   // 0x00000001417F9F58

struct Callable_000000014134B2E0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    void* pField_10;
    void* pField_18;
    RefCount_000000014134B2E0* pRep_20;
};

// 0x000000014134B2E0
Callable_000000014134B2E0* sub_000000014134B2E0(const Callable_000000014134B2E0* pThis, Callable_000000014134B2E0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->pField_10 = pThis->pField_10;
    pWhere->pField_18 = pThis->pField_18;
    RefCount_000000014134B2E0* pRep = pThis->pRep_20;
    pWhere->pRep_20 = pRep;
    if (pRep)
        _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    pWhere->pVtbl = g_00000001417F9F58;
    return pWhere;
}
