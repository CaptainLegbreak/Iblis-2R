unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416F6EF0[];   // 0x00000001416F6EF0
extern void* g_00000001416D24C0[];   // 0x00000001416D24C0

struct Value_1411BD840
{
    void MergeFrom(const Value_1411BD840* pOther);   // 0x00000001411BD840

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
};

struct Bound_1410992C0
{
    Value_1411BD840 tValue;                 // 0x00
    unsigned long long nValue;              // 0x28
    char unk0x30[0x50 - 0x30];
    void* pTail;                            // 0x50
};
struct Event1410992C0
{
    void** pVTable;                         // 0x00
    Bound_1410992C0 tBound;                 // 0x08
};

__forceinline void CopyBound_1410992C0(Bound_1410992C0* pTo, const Bound_1410992C0* pFrom)
{
    Value_1411BD840* pValue = &pTo->tValue;
    pValue->pVtable = (void**)((const char*)g_00000001416F6EF0);
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014007FF80(pCount, &pFrom->nValue);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the bound values: copies the held value, the count and a pointer, then sets the final vtable.
// 0x00000001410992C0
Event1410992C0* sub_00000001410992C0(Event1410992C0* pEvent, const Bound_1410992C0* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    CopyBound_1410992C0(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001416D24C0;
    return pEvent;
}
