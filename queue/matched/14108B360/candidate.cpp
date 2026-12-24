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
extern void* g_00000001416ED190[];   // 0x00000001416ED190
extern void* g_00000001416D1650[];   // 0x00000001416D1650

struct Value_141163410
{
    void MergeFrom(const Value_141163410* pOther);   // 0x0000000141163410

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
};

struct Bound_14108B360
{
    unsigned long long nId;                 // 0x00
    Value_141163410 tValue;                 // 0x08
    Payload_1410B91F0 tPayload;             // 0x38
};
struct Event14108B360
{
    void** pVTable;                         // 0x00
    Bound_14108B360 tBound;                 // 0x08
};

__forceinline void CopyBound_14108B360(Bound_14108B360* pTo, const Bound_14108B360* pFrom)
{
    pTo->nId = pFrom->nId;
    Value_141163410* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416ED190;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->p28 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    new (&pTo->tPayload) Payload_1410B91F0(pFrom->tPayload);
}

// Constructor from the bound values: copies the id, the held value and the payload, then sets the final vtable.
// 0x000000014108B360
Event14108B360* sub_000000014108B360(Event14108B360* pEvent, const Bound_14108B360* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    CopyBound_14108B360(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001416D1650;
    return pEvent;
}
