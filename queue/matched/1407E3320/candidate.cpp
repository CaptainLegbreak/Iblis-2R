#include <new>

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014166C5B8[];   // 0x000000014166C5B8
typedef unsigned long long size_t;


struct Payload_14025E210
{
    char data[0xB8];

    Payload_14025E210(const Payload_14025E210& other);   // 0x00000001400F2880
};

struct Second_1407E3320
{
    char data[0x18];

    Second_1407E3320(const Second_1407E3320& other);   // 0x00000001407E0550
};

struct Bound_1407E3320
{
    Payload_14025E210 tPayload;             // 0x00
    Second_1407E3320 tSecond;               // 0xB8
    int nArg;                               // 0xD0
};

struct Callable_1407E3320
{
    void** pVtbl;                           // 0x00
    Bound_1407E3320 tBound;                 // 0x08
};

__forceinline void CopyBound_1407E3320(Bound_1407E3320* pTo, const Bound_1407E3320* pFrom)
{
    new (&pTo->tPayload) Payload_14025E210(pFrom->tPayload);
    new (&pTo->tSecond) Second_1407E3320(pFrom->tSecond);
    pTo->nArg = pFrom->nArg;
}

// Copies the callable into pWhere: the bound payload, second object and int.
// 0x00000001407E3320
Callable_1407E3320* sub_00000001407E3320(const Callable_1407E3320* pThis, Callable_1407E3320* pWhere)
{
    const Bound_1407E3320* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_000000014162B7F8;
    CopyBound_1407E3320(&pWhere->tBound, pFrom);
    pWhere->pVtbl = g_000000014166C5B8;
    return pWhere;
}
