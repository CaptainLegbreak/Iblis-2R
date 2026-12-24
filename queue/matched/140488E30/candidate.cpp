// The virtual copy of a callable capturing a flag and an object: base vtable, flag, the object through its copy
// constructor String_000000014005D040, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141649AF8[];   // 0x0000000141649AF8
void String_000000014005D040(void* pTo, const void* pFrom);   // 0x000000014005D040

struct Callable_0000000140488E30
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    bool bFlag;              // 0x08
    alignas(8) char tObject[8];   // 0x10
};

// 0x0000000140488E30
Callable_0000000140488E30* sub_0000000140488E30(const Callable_0000000140488E30* pThis, Callable_0000000140488E30* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->bFlag = pThis->bFlag;
    String_000000014005D040(&pWhere->tObject, &pThis->tObject);
    pWhere->pVtbl = g_0000000141649AF8;
    return pWhere;
}
