struct Payload_14113D830
{
    void* aData[2];

    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern const char g_00000001417D9698[];   // 0x00000001417D9698
extern void* g_00000001417BEE68[];   // 0x00000001417BEE68

struct Value_1411E39E0
{
    void MergeFrom(const Value_1411E39E0* pOther);   // 0x00000001411E39E0

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
};

struct Callable_14110FED0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Value_1411E39E0 tValue;                 // 0x10
    Payload_14113D830 tPayload;             // 0x40
};

struct Source_14110FED0
{
    void* pContext;                         // 0x00
    Value_1411E39E0 tValue;                 // 0x08
    Payload_14113D830 tPayload;             // 0x38
};

// Constructs the callable from a source record: the context, then the held value and the payload.
// 0x000000014110FED0
Callable_14110FED0* sub_000000014110FED0(Callable_14110FED0* pThis, const Source_14110FED0* pOther)
{
    pThis->pVtbl = g_0000000141717548;
    pThis->pContext = pOther->pContext;
    Value_1411E39E0* pValue = &pThis->tValue;
    pValue->pVtable = (void**)g_00000001417D9698;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->p28 = nullptr;
    pValue->MergeFrom(&pOther->tValue);
    new (&pThis->tPayload) Payload_14113D830(pOther->tPayload);
    pThis->pVtbl = g_00000001417BEE68;
    return pThis;
}
