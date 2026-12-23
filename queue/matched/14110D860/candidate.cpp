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
extern void* g_00000001417DA508[];   // 0x00000001417DA508
extern void* g_00000001417BED48[];   // 0x00000001417BED48

struct Value_1411E7C50
{
    void MergeFrom(const Value_1411E7C50* pOther);   // 0x00000001411E7C50

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
};

struct Callable_14110D860
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Value_1411E7C50 tValue;                 // 0x10
    Payload_1413832F0 tPayload;             // 0x40
};

// Copies the callable into pWhere: the context, then the held value and the payload.
// 0x000000014110D860
Callable_14110D860* sub_000000014110D860(const Callable_14110D860* pThis, Callable_14110D860* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    Value_1411E7C50* pValue = &pWhere->tValue;
    pValue->pVtable = (void**)((const char*)g_00000001417DA508);
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->p28 = nullptr;
    pValue->MergeFrom(&pThis->tValue);
    new (&pWhere->tPayload) Payload_1413832F0(pThis->tPayload);
    pWhere->pVtbl = g_00000001417BED48;
    return pWhere;
}
