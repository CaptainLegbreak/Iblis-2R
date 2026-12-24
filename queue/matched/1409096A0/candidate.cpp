// The virtual copy of a callable holding 64 bytes of captures: base vtable, captures copied in place, derived vtable.
#include <new>

typedef unsigned long long size_t;


extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141672260[];   // 0x0000000141672260

struct Captures_1409096A0
{
    unsigned long long a[8];
};

struct Callable_1409096A0
{
    void** pVtbl;
    Captures_1409096A0 tCaptures;
};

// 0x00000001409096A0
Callable_1409096A0* sub_00000001409096A0(const Callable_1409096A0* pThis, Callable_1409096A0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_1409096A0(pThis->tCaptures);
    pWhere->pVtbl = g_0000000141672260;
    return pWhere;
}
