unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern const char g_00000001416F6998[];   // 0x00000001416F6998
extern void* g_00000001416D1CA0[];   // 0x00000001416D1CA0

struct Value_1411BDFD0
{
    void MergeFrom(const Value_1411BDFD0* pOther);   // 0x00000001411BDFD0

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
};

struct Bound_1410994D0
{
    Value_1411BDFD0 tValue;                 // 0x00
    unsigned long long nValue;              // 0x20
    char unk0x28[0x48 - 0x28];
    void* pTail;                            // 0x48
};
struct Event1410994D0
{
    void** pVTable;                         // 0x00
    Bound_1410994D0 tBound;                 // 0x08
};

__forceinline void CopyBound_1410994D0(Bound_1410994D0* pTo, const Bound_1410994D0* pFrom)
{
    Value_1411BDFD0* pValue = &pTo->tValue;
    pValue->pVtable = (void**)g_00000001416F6998;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014007FF80(pCount, &pFrom->nValue);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the bound values: copies the held value, the count and a pointer, then sets the final vtable.
// 0x00000001410994D0
Event1410994D0* sub_00000001410994D0(Event1410994D0* pEvent, const Bound_1410994D0* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    CopyBound_1410994D0(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001416D1CA0;
    return pEvent;
}
