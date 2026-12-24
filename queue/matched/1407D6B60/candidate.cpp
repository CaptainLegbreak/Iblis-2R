#include <new>

typedef unsigned long long size_t;


extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014166BD20[];   // 0x000000014166BD20

struct Payload_1407D6B60
{
    void* aData[2];

    Payload_1407D6B60(const Payload_1407D6B60& other);   // 0x0000000140522D90
};

struct Captures_1407D6B60
{
    int nValue;                     // 0x08
    Payload_1407D6B60 tPayload;            // 0x10
};

struct Callable_1407D6B60
{
    void** pVtbl;
    Captures_1407D6B60 tCaptures;
};

// 0x00000001407D6B60
Callable_1407D6B60* sub_00000001407D6B60(const Callable_1407D6B60* pThis, Callable_1407D6B60* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_1407D6B60(pThis->tCaptures);
    pWhere->pVtbl = g_000000014166BD20;
    return pWhere;
}
