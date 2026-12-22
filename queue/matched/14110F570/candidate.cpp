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
extern const char g_00000001417DA210[];   // 0x00000001417DA210
extern void* g_00000001417BEEC8[];   // 0x00000001417BEEC8

struct Value_1411E9730
{
    void MergeFrom(const Value_1411E9730* pOther);   // 0x00000001411E9730

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
};

struct Bound_14110F570
{
    unsigned long long nId;                 // 0x00
    Value_1411E9730 tValue;                 // 0x08
    Payload_14113D830 tPayload;             // 0x30
};
struct Event14110F570
{
    void** pVTable;                         // 0x00
    Bound_14110F570 tBound;                 // 0x08
};

__forceinline void CopyBound_14110F570(Bound_14110F570* pTo, const Bound_14110F570* pFrom)
{
    pTo->nId = pFrom->nId;
    Value_1411E9730* pValue = &pTo->tValue;
    pValue->pVtable = (void**)g_00000001417DA210;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    new (&pTo->tPayload) Payload_14113D830(pFrom->tPayload);
}

// Constructor from the bound values: copies the id, the held value and the payload, then sets the final vtable.
// 0x000000014110F570
Event14110F570* sub_000000014110F570(Event14110F570* pEvent, const Bound_14110F570* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    CopyBound_14110F570(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001417BEEC8;
    return pEvent;
}
