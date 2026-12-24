// The virtual copy of a callable whose capture holds a value and an object copied by its own copy helper.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D2550[];   // 0x00000001416D2550

struct Object_0000000141098430
{
    long long nState;
};

unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct Callable_0000000141098430
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pValue;
    Object_0000000141098430 tObject;
};

// 0x0000000141098430
Callable_0000000141098430* sub_0000000141098430(const Callable_0000000141098430* pThis, Callable_0000000141098430* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pValue = pThis->pValue;
    pWhere->tObject.nState = 1;
    sub_000000014007FF80((unsigned long long*)&pWhere->tObject, (const unsigned long long*)&pThis->tObject);
    pWhere->pVtbl = g_00000001416D2550;
    return pWhere;
}
