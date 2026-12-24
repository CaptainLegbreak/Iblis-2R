#include <new>

typedef unsigned long long size_t;


extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014166BD20[];   // 0x000000014166BD20

struct Payload_1407D6B20
{
    void* aData[2];

    Payload_1407D6B20(const Payload_1407D6B20& other);   // 0x000000014053F550
};

struct Captures_1407D6B20
{
    int nValue;                     // 0x08
    Payload_1407D6B20 tPayload;            // 0x10
};

struct Callable_1407D6B20
{
    void** pVtbl;
    Captures_1407D6B20 tCaptures;
};

// 0x00000001407D6B20
Callable_1407D6B20* sub_00000001407D6B20(const Callable_1407D6B20* pThis, Callable_1407D6B20* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_1407D6B20(pThis->tCaptures);
    pWhere->pVtbl = g_000000014166BD20;
    return pWhere;
}
