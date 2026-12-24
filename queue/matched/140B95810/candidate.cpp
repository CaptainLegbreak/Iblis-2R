#include <new>

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014169F2A8[];   // 0x000000014169F2A8
typedef unsigned long long size_t;


struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};

struct Bound_140B95810
{
    Payload_1412F4B00 tPayload;     // 0x00
    char pad10[0x18];
    int nValue;                     // 0x28
    void* pContext;                 // 0x30

    void CopyFrom(const Bound_140B95810& other)
    {
        new (&tPayload) Payload_1412F4B00(other.tPayload);
        nValue = other.nValue;
        pContext = other.pContext;
    }
};

struct Callable_140B95810
{
    void** pVtbl;                   // 0x00
    Bound_140B95810 tBound;          // 0x08
};

// Copies the callable into the given storage.
// 0x0000000140B95810
Callable_140B95810* sub_0000000140B95810(const Callable_140B95810* pThis, Callable_140B95810* pWhere)
{
    const Bound_140B95810* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tBound.CopyFrom(*pFrom);
    pWhere->pVtbl = g_000000014169F2A8;
    return pWhere;
}
