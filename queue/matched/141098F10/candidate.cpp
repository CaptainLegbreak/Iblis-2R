unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416F6AC8[];   // 0x00000001416F6AC8
extern void* g_00000001416D1DC0[];   // 0x00000001416D1DC0

struct Value_1411B8A00
{
    void MergeFrom(const Value_1411B8A00* pOther);   // 0x00000001411B8A00

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};

struct Bound_141098F10
{
    unsigned long long nId;                 // 0x00
    Value_1411B8A00 tValue;                 // 0x08
    unsigned long long nValue;              // 0x20
};
struct Event141098F10
{
    void** pVTable;                         // 0x00
    Bound_141098F10 tBound;                 // 0x08
};

__forceinline void CopyBound_141098F10(Bound_141098F10* pTo, const Bound_141098F10* pFrom)
{
    pTo->nId = pFrom->nId;
    Value_1411B8A00* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416F6AC8;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014007FF80(pCount, &pFrom->nValue);
}

// Constructor from the bound values: copies the id, the held value and the count, then sets the final vtable.
// 0x0000000141098F10
Event141098F10* sub_0000000141098F10(Event141098F10* pEvent, const Bound_141098F10* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    CopyBound_141098F10(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001416D1DC0;
    return pEvent;
}
