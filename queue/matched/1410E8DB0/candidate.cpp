struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern void* g_00000001417BD3B0[];   // 0x00000001417BD3B0

struct Value_1410F4EE0
{
    void MergeFrom(const Value_1410F4EE0* pOther);   // 0x0000000141175800

    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
};

struct Callable_1410E8DB0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Value_1410F4EE0 tValue;                 // 0x10
    Payload_1413832F0 tPayload;             // 0x30
};

// Copies the callable into pWhere: the context, then the held value and the payload.
// 0x00000001410E8DB0
Callable_1410E8DB0* sub_00000001410E8DB0(const Callable_1410E8DB0* pThis, Callable_1410E8DB0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    Value_1410F4EE0* pValue = &pWhere->tValue;
    pValue->pVtable = g_00000001417CBD98;
    pValue->pData = nullptr;
    pValue->nSize = 0;
    pValue->nCapacity = 0;
    pValue->nFlags = 0;
    pValue->MergeFrom(&pThis->tValue);
    new (&pWhere->tPayload) Payload_1413832F0(pThis->tPayload);
    pWhere->pVtbl = g_00000001417BD3B0;
    return pWhere;
}
