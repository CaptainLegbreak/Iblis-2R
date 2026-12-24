#include <new>

typedef unsigned long long size_t;


extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A0CF8[];   // 0x00000001416A0CF8

struct String_000000014005D040
{
    void* aData[2];

    String_000000014005D040(const String_000000014005D040& other);   // 0x000000014005D040
};

struct Captures_140BB2B50
{
    void* pValue;                   // 0x08
    String_000000014005D040 tPayload;            // 0x10
};

struct Callable_140BB2B50
{
    void** pVtbl;
    Captures_140BB2B50 tCaptures;
};

// 0x0000000140BB2B50
Callable_140BB2B50* sub_0000000140BB2B50(const Callable_140BB2B50* pThis, Callable_140BB2B50* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_140BB2B50(pThis->tCaptures);
    pWhere->pVtbl = g_00000001416A0CF8;
    return pWhere;
}
