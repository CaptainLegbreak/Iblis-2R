struct Payload_1410B91F0
{
    void* aData[2];

    Payload_1410B91F0(const Payload_1410B91F0& other);   // 0x00000001400660D0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern const char g_00000001416EC3A0[];   // 0x00000001416EC3A0
extern void* g_00000001416D16E0[];   // 0x00000001416D16E0

struct Value_141168EE0
{
    void MergeFrom(const Value_141168EE0* pOther);   // 0x0000000141168EE0

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
};

struct Callable_14108B870
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Value_141168EE0 tValue;                 // 0x10
    Payload_1410B91F0 tPayload;             // 0x40
};

struct Source_14108B870
{
    void* pContext;                         // 0x00
    Value_141168EE0 tValue;                 // 0x08
    Payload_1410B91F0 tPayload;             // 0x38
};

// Constructs the callable from a source record: the context, then the held value and the payload.
// 0x000000014108B870
Callable_14108B870* sub_000000014108B870(Callable_14108B870* pThis, const Source_14108B870* pOther)
{
    pThis->pVtbl = g_000000014162B7F8;
    pThis->pContext = pOther->pContext;
    Value_141168EE0* pValue = &pThis->tValue;
    pValue->pVtable = (void**)g_00000001416EC3A0;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->p28 = nullptr;
    pValue->MergeFrom(&pOther->tValue);
    new (&pThis->tPayload) Payload_1410B91F0(pOther->tPayload);
    pThis->pVtbl = g_00000001416D16E0;
    return pThis;
}
