struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416EDEA0[];   // 0x00000001416EDEA0
extern void* g_00000001416D1620[];   // 0x00000001416D1620

struct Value_141176710
{
    void MergeFrom(const Value_141176710* pOther);   // 0x0000000141176710

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
};

struct Callable_141089B60
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Value_141176710 tValue;                 // 0x10
    Payload_1412F4B00 tPayload;             // 0x30
};

// Copies the callable into pWhere: the context, then the held value and the payload.
// 0x0000000141089B60
Callable_141089B60* sub_0000000141089B60(const Callable_141089B60* pThis, Callable_141089B60* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    Value_141176710* pValue = &pWhere->tValue;
    pValue->pVtable = g_00000001416EDEA0;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->MergeFrom(&pThis->tValue);
    new (&pWhere->tPayload) Payload_1412F4B00(pThis->tPayload);
    pWhere->pVtbl = g_00000001416D1620;
    return pWhere;
}
