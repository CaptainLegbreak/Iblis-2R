// The virtual copy of a callable holding 64 bytes of captures: base vtable, captures copied in place, derived vtable.
#include <new>

typedef unsigned long long size_t;


extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern char g_000000014166EE60[];   // 0x000000014166EE60

struct Captures_14088F5A0
{
    unsigned long long a[8];
};

struct Callable_14088F5A0
{
    char* pVtbl;
    Captures_14088F5A0 tCaptures;
};

// 0x000000014088F5A0
Callable_14088F5A0* sub_000000014088F5A0(const Callable_14088F5A0* pThis, Callable_14088F5A0* pWhere)
{
    pWhere->pVtbl = (char*)g_000000014162BCF0;
    new (&pWhere->tCaptures) Captures_14088F5A0(pThis->tCaptures);
    pWhere->pVtbl = g_000000014166EE60;
    return pWhere;
}
