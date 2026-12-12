// The virtual copy of a callable whose capture holds a value and an object copied by its own copy helper.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141800D78[];   // 0x0000000141800D78

struct Object_0000000141386760
{
    long long nState;
};

void sub_00000001400781C0(Object_0000000141386760* pThis, const Object_0000000141386760* pOther);   // 0x00000001400781C0

struct Callable_0000000141386760
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pValue;
    Object_0000000141386760 tObject;
};

// 0x0000000141386760
Callable_0000000141386760* sub_0000000141386760(const Callable_0000000141386760* pThis, Callable_0000000141386760* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pValue = pThis->pValue;
    pWhere->tObject.nState = 1;
    sub_00000001400781C0(&pWhere->tObject, &pThis->tObject);
    pWhere->pVtbl = g_0000000141800D78;
    return pWhere;
}
