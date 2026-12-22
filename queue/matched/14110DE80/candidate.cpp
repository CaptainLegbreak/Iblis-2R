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
extern void* g_00000001417D9CA0[];   // 0x00000001417D9CA0
extern void* g_00000001417BE928[];   // 0x00000001417BE928

struct Value_1411E16D0
{
    void MergeFrom(const Value_1411E16D0* pOther);   // 0x00000001411E16D0

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
};

struct Callable_14110DE80
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Value_1411E16D0 tValue;                 // 0x10
    Payload_1413832F0 tPayload;             // 0x38
};

// Copies the callable into pWhere: the context, then the held value and the payload.
// 0x000000014110DE80
Callable_14110DE80* sub_000000014110DE80(const Callable_14110DE80* pThis, Callable_14110DE80* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    Value_1411E16D0* pValue = &pWhere->tValue;
    pValue->pVtable = g_00000001417D9CA0;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->MergeFrom(&pThis->tValue);
    new (&pWhere->tPayload) Payload_1413832F0(pThis->tPayload);
    pWhere->pVtbl = g_00000001417BE928;
    return pWhere;
}
