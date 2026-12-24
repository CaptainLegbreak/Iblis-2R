unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416E83D8[];   // 0x00000001416E83D8
extern void* g_00000001416D27F0[];   // 0x00000001416D27F0

struct Value_141155930
{
    void MergeFrom(const Value_141155930* pOther);   // 0x0000000141155930

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
};

struct Bound_1410A0C50
{
    unsigned long long nId;                 // 0x00
    Value_141155930 tValue;                 // 0x08
    unsigned long long nValue;              // 0x40
};
struct Event1410A0C50
{
    void** pVTable;                         // 0x00
    Bound_1410A0C50 tBound;                 // 0x08
};

__forceinline void CopyBound_1410A0C50(Bound_1410A0C50* pTo, const Bound_1410A0C50* pFrom)
{
    pTo->nId = pFrom->nId;
    Value_141155930* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416E83D8;
    pValue->p08 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->n28 = 0;
    pValue->p10 = nullptr;
    pValue->n30 = 0;
    pValue->MergeFrom(&pFrom->tValue);
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014007FF80(pCount, &pFrom->nValue);
}

// Constructor from the bound values: copies the id, the held value and the count, then sets the final vtable.
// 0x00000001410A0C50
Event1410A0C50* sub_00000001410A0C50(Event1410A0C50* pEvent, const Bound_1410A0C50* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    CopyBound_1410A0C50(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001416D27F0;
    return pEvent;
}
