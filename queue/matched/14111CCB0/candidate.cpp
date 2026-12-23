// The virtual copy of a callable whose capture holds a value and an object copied by its own copy helper.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF610[];   // 0x00000001417BF610

struct Storage_1400781C0
{
    long long nState;
};

Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Callable_000000014111CCB0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pValue;
    Storage_1400781C0 tObject;
};

// 0x000000014111CCB0
Callable_000000014111CCB0* sub_000000014111CCB0(const Callable_000000014111CCB0* pThis, Callable_000000014111CCB0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pValue = pThis->pValue;
    pWhere->tObject.nState = 1;
    sub_00000001400781C0(&pWhere->tObject, (Storage_1400781C0*)&pThis->tObject);
    pWhere->pVtbl = g_00000001417BF610;
    return pWhere;
}
