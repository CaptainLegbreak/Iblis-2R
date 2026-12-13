// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_000000014134B720
{
    void** pVtbl;
    long nUses;
    long nWeaks;
};

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417F9F28[];   // 0x00000001417F9F28

struct Callable_000000014134B720
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    RefCount_000000014134B720* pRep_10;
    void* pField_18;
    void* pField_20;
};

// 0x000000014134B720
Callable_000000014134B720* sub_000000014134B720(const Callable_000000014134B720* pThis, Callable_000000014134B720* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pField_8 = pThis->pField_8;
    RefCount_000000014134B720* pRep = pThis->pRep_10;
    pWhere->pRep_10 = pRep;
    if (pRep)
        _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    pWhere->pField_18 = pThis->pField_18;
    pWhere->pField_20 = pThis->pField_20;
    pWhere->pVtbl = g_00000001417F9F28;
    return pWhere;
}
