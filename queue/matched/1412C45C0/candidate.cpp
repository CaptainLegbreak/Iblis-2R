// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_00000001412C45C0
{
    void** pVtbl;
    long nUses;
    long nWeaks;
};

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014170C8A8[];   // 0x000000014170C8A8

struct Callable_00000001412C45C0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    RefCount_00000001412C45C0* pRep_10;
    void* pField_18;
    void* pField_20;
};

// 0x00000001412C45C0
Callable_00000001412C45C0* sub_00000001412C45C0(const Callable_00000001412C45C0* pThis, Callable_00000001412C45C0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pField_8 = pThis->pField_8;
    RefCount_00000001412C45C0* pRep = pThis->pRep_10;
    pWhere->pRep_10 = pRep;
    if (pRep)
        _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    pWhere->pField_18 = pThis->pField_18;
    pWhere->pField_20 = pThis->pField_20;
    pWhere->pVtbl = g_000000014170C8A8;
    return pWhere;
}
