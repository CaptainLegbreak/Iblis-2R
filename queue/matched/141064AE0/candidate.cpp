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
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern void* g_00000001416CFDC0[];   // 0x00000001416CFDC0

struct Value_141070BA0
{
    void MergeFrom(const Value_141070BA0* pOther);   // 0x00000001410F1350

    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
};

struct Callable_141064AE0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Value_141070BA0 tValue;                 // 0x10
    Payload_1412F4B00 tPayload;             // 0x30
};

// Copies the callable into pWhere: the context, then the held value and the payload.
// 0x0000000141064AE0
Callable_141064AE0* sub_0000000141064AE0(const Callable_141064AE0* pThis, Callable_141064AE0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    Value_141070BA0* pValue = &pWhere->tValue;
    pValue->pVtable = g_00000001416DE3E8;
    pValue->pData = nullptr;
    pValue->nSize = 0;
    pValue->nCapacity = 0;
    pValue->nFlags = 0;
    pValue->MergeFrom(&pThis->tValue);
    new (&pWhere->tPayload) Payload_1412F4B00(pThis->tPayload);
    pWhere->pVtbl = g_00000001416CFDC0;
    return pWhere;
}
