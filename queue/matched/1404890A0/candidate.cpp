// The virtual copy of a callable capturing a flag and an object: base vtable, flag, the object through its copy
// constructor String_000000014005D040, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141649900[];   // 0x0000000141649900
void String_000000014005D040(void* pTo, const void* pFrom);   // 0x000000014005D040

struct Callable_00000001404890A0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    bool bFlag;              // 0x08
    alignas(8) char tObject[8];   // 0x10
};

// 0x00000001404890A0
Callable_00000001404890A0* sub_00000001404890A0(const Callable_00000001404890A0* pThis, Callable_00000001404890A0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->bFlag = pThis->bFlag;
    String_000000014005D040(&pWhere->tObject, &pThis->tObject);
    pWhere->pVtbl = g_0000000141649900;
    return pWhere;
}
