// The virtual copy of a callable whose capture holds a value and an object copied by its own copy helper.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BFA70[];   // 0x00000001417BFA70

struct Object_000000014111CB60
{
    long long nState;
};

unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct Callable_000000014111CB60
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pValue;
    Object_000000014111CB60 tObject;
};

// 0x000000014111CB60
Callable_000000014111CB60* sub_000000014111CB60(const Callable_000000014111CB60* pThis, Callable_000000014111CB60* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pValue = pThis->pValue;
    pWhere->tObject.nState = 1;
    sub_000000014008F8C0((unsigned long long*)&pWhere->tObject, (const unsigned long long*)&pThis->tObject);
    pWhere->pVtbl = g_00000001417BFA70;
    return pWhere;
}
