// The virtual copy of a callable capturing a flag and an object: base vtable, flag, the object through its copy
// constructor String_000000014005D060, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141736598[];   // 0x0000000141736598
void String_000000014005D060(void* pTo, const void* pFrom);   // 0x000000014005D060

struct Callable_00000001404D5550
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    bool bFlag;              // 0x08
    alignas(8) char tObject[8];   // 0x10
};

// 0x00000001404D5550
Callable_00000001404D5550* sub_00000001404D5550(const Callable_00000001404D5550* pThis, Callable_00000001404D5550* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->bFlag = pThis->bFlag;
    String_000000014005D060(&pWhere->tObject, &pThis->tObject);
    pWhere->pVtbl = g_0000000141736598;
    return pWhere;
}
