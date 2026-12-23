unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern void* g_00000001417BDD98[];   // 0x00000001417BDD98

struct Value_1410F4EE0
{
    void MergeFrom(const Value_1410F4EE0* pOther);   // 0x0000000141175800

    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
};

struct Bound_1410F9BD0
{
    unsigned long long nId;                 // 0x00
    Value_1410F4EE0 tValue;                 // 0x08
    unsigned long long nValue;              // 0x28
};
struct Event1410F9BD0
{
    void** pVTable;                         // 0x00
    Bound_1410F9BD0 tBound;                 // 0x08
};

__forceinline void CopyBound_1410F9BD0(Bound_1410F9BD0* pTo, const Bound_1410F9BD0* pFrom)
{
    pTo->nId = pFrom->nId;
    Value_1410F4EE0* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417CBD98;
    pValue->pData = nullptr;
    pValue->nSize = 0;
    pValue->nCapacity = 0;
    pValue->nFlags = 0;
    pValue->MergeFrom(&pFrom->tValue);
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014008F8C0(pCount, &pFrom->nValue);
}

// Constructor from the bound values: copies the id, the held value and the count, then sets the final vtable.
// 0x00000001410F9BD0
Event1410F9BD0* sub_00000001410F9BD0(Event1410F9BD0* pEvent, const Bound_1410F9BD0* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    CopyBound_1410F9BD0(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001417BDD98;
    return pEvent;
}
