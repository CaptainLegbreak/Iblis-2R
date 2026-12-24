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
extern const char g_00000001416EBEE0[];   // 0x00000001416EBEE0
extern void* g_00000001416D1230[];   // 0x00000001416D1230

struct Value_1411603B0
{
    void MergeFrom(const Value_1411603B0* pOther);   // 0x00000001411603B0

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
};

struct Bound_14108BBE0
{
    unsigned long long nId;                 // 0x00
    Value_1411603B0 tValue;                 // 0x08
    Payload_1410B91F0 tPayload;             // 0x30
};
struct Event14108BBE0
{
    void** pVTable;                         // 0x00
    Bound_14108BBE0 tBound;                 // 0x08
};

__forceinline void CopyBound_14108BBE0(Bound_14108BBE0* pTo, const Bound_14108BBE0* pFrom)
{
    pTo->nId = pFrom->nId;
    Value_1411603B0* pValue = &pTo->tValue;
    pValue->pVtable = (void**)g_00000001416EBEE0;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    new (&pTo->tPayload) Payload_1410B91F0(pFrom->tPayload);
}

// Constructor from the bound values: copies the id, the held value and the payload, then sets the final vtable.
// 0x000000014108BBE0
Event14108BBE0* sub_000000014108BBE0(Event14108BBE0* pEvent, const Bound_14108BBE0* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    CopyBound_14108BBE0(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001416D1230;
    return pEvent;
}
