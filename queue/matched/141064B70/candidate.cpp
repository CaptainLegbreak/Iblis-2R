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
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern void* g_00000001416CFDC0[];   // 0x00000001416CFDC0

struct Value_141070BA0
{
    void MergeFrom(const Value_141070BA0* pOther);   // 0x00000001410F1350

    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
};

struct Bound_141064B70
{
    unsigned long long nId;                 // 0x00
    Value_141070BA0 tValue;                 // 0x08
    Payload_1410B91F0 tPayload;             // 0x28
};
struct Event141064B70
{
    void** pVTable;                         // 0x00
    Bound_141064B70 tBound;                 // 0x08
};

__forceinline void CopyBound_141064B70(Bound_141064B70* pTo, const Bound_141064B70* pFrom)
{
    pTo->nId = pFrom->nId;
    Value_141070BA0* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416DE3E8;
    pValue->pData = nullptr;
    pValue->nSize = 0;
    pValue->nCapacity = 0;
    pValue->nFlags = 0;
    pValue->MergeFrom(&pFrom->tValue);
    new (&pTo->tPayload) Payload_1410B91F0(pFrom->tPayload);
}

// Constructor from the bound values: copies the id, the held value and the payload, then sets the final vtable.
// 0x0000000141064B70
Event141064B70* sub_0000000141064B70(Event141064B70* pEvent, const Bound_141064B70* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    CopyBound_141064B70(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001416CFDC0;
    return pEvent;
}
