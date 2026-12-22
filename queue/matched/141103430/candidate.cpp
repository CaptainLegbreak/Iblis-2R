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
extern void* g_00000001417D2968[];   // 0x00000001417D2968
extern void* g_00000001417BE630[];   // 0x00000001417BE630

struct Value_1411C3C30
{
    void MergeFrom(const Value_1411C3C30* pOther);   // 0x00000001411C3C30

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    int n40;                                // 0x40
};

struct Bound_141103430
{
    Payload_14113D830 tPayload;             // 0x00
    char unk0x10[0x28 - 0x10];
    Value_1411C3C30 tValue;                 // 0x28
    char unk0x70[0x80 - 0x70];
    void* pTail;                            // 0x80
};
struct Source_141103430
{
    unsigned long long nId;                 // 0x00
    Bound_141103430 tBound;                 // 0x08
};
struct Event141103430
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_141103430 tBound;                 // 0x10
};

__forceinline void CopyBound_141103430(Bound_141103430* pTo, const Bound_141103430* pFrom)
{
    new (&pTo->tPayload) Payload_14113D830(pFrom->tPayload);
    Value_1411C3C30* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417D2968;
    pValue->p08 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->n28 = 0;
    pValue->p30 = nullptr;
    pValue->p38 = nullptr;
    pValue->n40 = 0;
    pValue->p10 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the source: copies the id, the payload, the held value and a pointer, then sets the final vtable.
// 0x0000000141103430
Event141103430* sub_0000000141103430(Event141103430* pEvent, const Source_141103430* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    CopyBound_141103430(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001417BE630;
    return pEvent;
}
