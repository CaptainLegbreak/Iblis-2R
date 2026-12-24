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
extern void* g_00000001416EC580[];   // 0x00000001416EC580
extern void* g_00000001416D18A0[];   // 0x00000001416D18A0

struct Value_141164770
{
    void MergeFrom(const Value_141164770* pOther);   // 0x0000000141164770

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
};

struct Callable_1410898D0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Value_141164770 tValue;                 // 0x10
    Payload_1412F4B00 tPayload;             // 0x40
};

// Copies the callable into pWhere: the context, then the held value and the payload.
// 0x00000001410898D0
Callable_1410898D0* sub_00000001410898D0(const Callable_1410898D0* pThis, Callable_1410898D0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    Value_141164770* pValue = &pWhere->tValue;
    pValue->pVtable = (void**)((const char*)g_00000001416EC580);
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->p28 = nullptr;
    pValue->MergeFrom(&pThis->tValue);
    new (&pWhere->tPayload) Payload_1412F4B00(pThis->tPayload);
    pWhere->pVtbl = g_00000001416D18A0;
    return pWhere;
}
