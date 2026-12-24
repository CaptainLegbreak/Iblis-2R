unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern void* g_00000001416D2490[];   // 0x00000001416D2490

struct Value_141070BA0
{
    void MergeFrom(const Value_141070BA0* pOther);   // 0x00000001410F1350

    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
};

struct Bound_141099440
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    Value_141070BA0 tValue;                 // 0x28
    void* pTail;                            // 0x48
};
struct Source_141099440
{
    unsigned long long nId;                 // 0x00
    Bound_141099440 tBound;                 // 0x08
};
struct Event141099440
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_141099440 tBound;                 // 0x10
};

__forceinline void CopyBound_141099440(Bound_141099440* pTo, const Bound_141099440* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014007FF80(pCount, &pFrom->nValue);
    Value_141070BA0* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416DE3E8;
    pValue->pData = nullptr;
    pValue->nSize = 0;
    pValue->nCapacity = 0;
    pValue->nFlags = 0;
    pValue->MergeFrom(&pFrom->tValue);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the source: copies the id, the count, the held value and a pointer, then sets the final vtable.
// 0x0000000141099440
Event141099440* sub_0000000141099440(Event141099440* pEvent, const Source_141099440* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    CopyBound_141099440(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001416D2490;
    return pEvent;
}
