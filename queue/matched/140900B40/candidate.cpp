// The virtual copy of a callable holding 64 bytes of captures: base vtable, captures copied in place, derived vtable.
#include <new>

typedef unsigned long long size_t;


extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern char g_000000014175C050[];   // 0x000000014175C050

struct Captures_140900B40
{
    unsigned long long a[8];
};

struct Callable_140900B40
{
    char* pVtbl;
    Captures_140900B40 tCaptures;
};

// 0x0000000140900B40
Callable_140900B40* sub_0000000140900B40(const Callable_140900B40* pThis, Callable_140900B40* pWhere)
{
    pWhere->pVtbl = (char*)g_0000000141717B20;
    new (&pWhere->tCaptures) Captures_140900B40(pThis->tCaptures);
    pWhere->pVtbl = g_000000014175C050;
    return pWhere;
}
