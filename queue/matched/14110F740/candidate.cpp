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

struct Bound_14110F740
{
    unsigned long long nId;                 // 0x00
    Value_1411E7C50 tValue;                 // 0x08
    Payload_14113D830 tPayload;             // 0x38
};
struct Event14110F740
{
    void** pVTable;                         // 0x00
    Bound_14110F740 tBound;                 // 0x08
};

__forceinline void CopyBound_14110F740(Bound_14110F740* pTo, const Bound_14110F740* pFrom)
{
    pTo->nId = pFrom->nId;
    Value_1411E7C50* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417DA508;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->p28 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    new (&pTo->tPayload) Payload_14113D830(pFrom->tPayload);
}

// Constructor from the bound values: copies the id, the held value and the payload, then sets the final vtable.
// 0x000000014110F740
Event14110F740* sub_000000014110F740(Event14110F740* pEvent, const Bound_14110F740* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    CopyBound_14110F740(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001417BED48;
    return pEvent;
}
