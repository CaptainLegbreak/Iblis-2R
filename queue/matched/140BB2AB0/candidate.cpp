#include <new>

typedef unsigned long long size_t;


extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A0CB8[];   // 0x00000001416A0CB8

struct String_000000014005D040
{
    void* aData[2];

    String_000000014005D040(const String_000000014005D040& other);   // 0x000000014005D040
};

struct Captures_140BB2AB0
{
    void* pValue;                   // 0x08
    String_000000014005D040 tPayload;            // 0x10
};

struct Callable_140BB2AB0
{
    void** pVtbl;
    Captures_140BB2AB0 tCaptures;
};

// 0x0000000140BB2AB0
Callable_140BB2AB0* sub_0000000140BB2AB0(const Callable_140BB2AB0* pThis, Callable_140BB2AB0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_140BB2AB0(pThis->tCaptures);
    pWhere->pVtbl = g_00000001416A0CB8;
    return pWhere;
}
