unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern const char g_00000001416FA7B0[];   // 0x00000001416FA7B0
extern void* g_00000001416D2648[];   // 0x00000001416D2648

struct Value_1411D5B40
{
    void MergeFrom(const Value_1411D5B40* pOther);   // 0x00000001411D5B40

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
};

struct Bound_14109E530
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    Value_1411D5B40 tValue;                 // 0x28
    char unk0x50[0x60 - 0x50];
    void* pTail;                            // 0x60
};
struct Source_14109E530
{
    unsigned long long nId;                 // 0x00
    Bound_14109E530 tBound;                 // 0x08
};
struct Event14109E530
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_14109E530 tBound;                 // 0x10
};

__forceinline void CopyBound_14109E530(Bound_14109E530* pTo, const Bound_14109E530* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014007FF80(pCount, &pFrom->nValue);
    Value_1411D5B40* pValue = &pTo->tValue;
    pValue->pVtable = (void**)g_00000001416FA7B0;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the source: copies the id, the count, the held value and a pointer, then sets the final vtable.
// 0x000000014109E530
Event14109E530* sub_000000014109E530(Event14109E530* pEvent, const Source_14109E530* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    CopyBound_14109E530(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001416D2648;
    return pEvent;
}
