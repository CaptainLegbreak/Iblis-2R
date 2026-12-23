unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417E4530[];   // 0x00000001417E4530
extern void* g_00000001417BFA10[];   // 0x00000001417BFA10

struct Value_1412421E0
{
    void MergeFrom(const Value_1412421E0* pOther);   // 0x00000001412421E0

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
};

struct Bound_14111D9F0
{
    Value_1412421E0 tValue;                 // 0x00
    unsigned long long nValue;              // 0x28
    char unk0x30[0x50 - 0x30];
    void* pTail;                            // 0x50
};
struct Event14111D9F0
{
    void** pVTable;                         // 0x00
    Bound_14111D9F0 tBound;                 // 0x08
};

__forceinline void CopyBound_14111D9F0(Bound_14111D9F0* pTo, const Bound_14111D9F0* pFrom)
{
    Value_1412421E0* pValue = &pTo->tValue;
    pValue->pVtable = (void**)((const char*)g_00000001417E4530);
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014008F8C0(pCount, &pFrom->nValue);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the bound values: copies the held value, the count and a pointer, then sets the final vtable.
// 0x000000014111D9F0
Event14111D9F0* sub_000000014111D9F0(Event14111D9F0* pEvent, const Bound_14111D9F0* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    CopyBound_14111D9F0(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001417BFA10;
    return pEvent;
}
