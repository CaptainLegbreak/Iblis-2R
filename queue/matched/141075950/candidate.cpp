unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern void* g_00000001416D0758[];   // 0x00000001416D0758

struct Value_141070BA0
{
    void MergeFrom(const Value_141070BA0* pOther);   // 0x00000001410F1350

    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
};

struct Bound_141075950
{
    unsigned long long nId;                 // 0x00
    Value_141070BA0 tValue;                 // 0x08
    unsigned long long nValue;              // 0x28
};
struct Event141075950
{
    void** pVTable;                         // 0x00
    Bound_141075950 tBound;                 // 0x08
};

__forceinline void CopyBound_141075950(Bound_141075950* pTo, const Bound_141075950* pFrom)
{
    pTo->nId = pFrom->nId;
    Value_141070BA0* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416DE3E8;
    pValue->pData = nullptr;
    pValue->nSize = 0;
    pValue->nCapacity = 0;
    pValue->nFlags = 0;
    pValue->MergeFrom(&pFrom->tValue);
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014007FF80(pCount, &pFrom->nValue);
}

// Constructor from the bound values: copies the id, the held value and the count, then sets the final vtable.
// 0x0000000141075950
Event141075950* sub_0000000141075950(Event141075950* pEvent, const Bound_141075950* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    CopyBound_141075950(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001416D0758;
    return pEvent;
}
