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
extern const char g_00000001416ECAF0[];   // 0x00000001416ECAF0
extern void* g_00000001416D1870[];   // 0x00000001416D1870

struct Value_141167DC0
{
    void MergeFrom(const Value_141167DC0* pOther);   // 0x0000000141167DC0

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
};

struct Callable_141089140
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Value_141167DC0 tValue;                 // 0x10
    Payload_1412F4B00 tPayload;             // 0x38
};

// Copies the callable into pWhere: the context, then the held value and the payload.
// 0x0000000141089140
Callable_141089140* sub_0000000141089140(const Callable_141089140* pThis, Callable_141089140* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    Value_141167DC0* pValue = &pWhere->tValue;
    pValue->pVtable = (void**)g_00000001416ECAF0;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->MergeFrom(&pThis->tValue);
    new (&pWhere->tPayload) Payload_1412F4B00(pThis->tPayload);
    pWhere->pVtbl = g_00000001416D1870;
    return pWhere;
}
