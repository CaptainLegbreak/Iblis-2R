unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
extern void* g_0000000141717548[];   // 0x0000000141717548
extern const char g_00000001417E7E80[];   // 0x00000001417E7E80
extern void* g_00000001417BFC78[];   // 0x00000001417BFC78

struct Value_14125A4E0
{
    void MergeFrom(const Value_14125A4E0* pOther);   // 0x000000014125A4E0

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
};

struct Bound_141122C60
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    Value_14125A4E0 tValue;                 // 0x28
    char unk0x50[0x60 - 0x50];
    void* pTail;                            // 0x60
};
struct Source_141122C60
{
    unsigned long long nId;                 // 0x00
    Bound_141122C60 tBound;                 // 0x08
};
struct Event141122C60
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_141122C60 tBound;                 // 0x10
};

__forceinline void CopyBound_141122C60(Bound_141122C60* pTo, const Bound_141122C60* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014008F8C0(pCount, &pFrom->nValue);
    Value_14125A4E0* pValue = &pTo->tValue;
    pValue->pVtable = (void**)g_00000001417E7E80;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the source: copies the id, the count, the held value and a pointer, then sets the final vtable.
// 0x0000000141122C60
Event141122C60* sub_0000000141122C60(Event141122C60* pEvent, const Source_141122C60* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    CopyBound_141122C60(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001417BFC78;
    return pEvent;
}
