// The virtual copy of a callable whose capture holds a value and an object copied by its own copy helper.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D2550[];   // 0x00000001416D2550

struct Storage_14006E5A0
{
    long long nState;
};

Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Callable_0000000141098480
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pValue;
    Storage_14006E5A0 tObject;
};

// 0x0000000141098480
Callable_0000000141098480* sub_0000000141098480(const Callable_0000000141098480* pThis, Callable_0000000141098480* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pValue = pThis->pValue;
    pWhere->tObject.nState = 1;
    sub_000000014006E5A0(&pWhere->tObject, (Storage_14006E5A0*)&pThis->tObject);
    pWhere->pVtbl = g_00000001416D2550;
    return pWhere;
}
