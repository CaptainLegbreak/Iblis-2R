unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417D5A60[];   // 0x00000001417D5A60
extern void* g_00000001417BFDA0[];   // 0x00000001417BFDA0

struct Value_1411DA170
{
    void MergeFrom(const Value_1411DA170* pOther);   // 0x00000001411DA170

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
};

struct Bound_141125380
{
    unsigned long long nId;                 // 0x00
    Value_1411DA170 tValue;                 // 0x08
    unsigned long long nValue;              // 0x40
};
struct Event141125380
{
    void** pVTable;                         // 0x00
    Bound_141125380 tBound;                 // 0x08
};

__forceinline void CopyBound_141125380(Bound_141125380* pTo, const Bound_141125380* pFrom)
{
    pTo->nId = pFrom->nId;
    Value_1411DA170* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417D5A60;
    pValue->p08 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->n28 = 0;
    pValue->p10 = nullptr;
    pValue->n30 = 0;
    pValue->MergeFrom(&pFrom->tValue);
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014008F8C0(pCount, &pFrom->nValue);
}

// Constructor from the bound values: copies the id, the held value and the count, then sets the final vtable.
// 0x0000000141125380
Event141125380* sub_0000000141125380(Event141125380* pEvent, const Bound_141125380* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    CopyBound_141125380(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001417BFDA0;
    return pEvent;
}
