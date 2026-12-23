unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417E3F40[];   // 0x00000001417E3F40
extern void* g_00000001417BF310[];   // 0x00000001417BF310

struct Value_14123D270
{
    void MergeFrom(const Value_14123D270* pOther);   // 0x000000014123D270

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};

struct Bound_14111D640
{
    unsigned long long nId;                 // 0x00
    Value_14123D270 tValue;                 // 0x08
    unsigned long long nValue;              // 0x20
};
struct Event14111D640
{
    void** pVTable;                         // 0x00
    Bound_14111D640 tBound;                 // 0x08
};

__forceinline void CopyBound_14111D640(Bound_14111D640* pTo, const Bound_14111D640* pFrom)
{
    pTo->nId = pFrom->nId;
    Value_14123D270* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417E3F40;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014008F8C0(pCount, &pFrom->nValue);
}

// Constructor from the bound values: copies the id, the held value and the count, then sets the final vtable.
// 0x000000014111D640
Event14111D640* sub_000000014111D640(Event14111D640* pEvent, const Bound_14111D640* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    CopyBound_14111D640(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001417BF310;
    return pEvent;
}
