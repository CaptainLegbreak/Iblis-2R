extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416F4DA8[];   // 0x00000001416F4DA8
extern void* g_00000001416D07B8[];   // 0x00000001416D07B8

struct Value_1411A7F80
{
    void MergeFrom(const Value_1411A7F80* pOther);   // 0x00000001411A7F80

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};

struct Bound_141075A70
{
    Value_1411A7F80 tValue;                 // 0x00
    char unk0x18[0x28 - 0x18];
    void* pTail;                            // 0x28
};
struct Source1410F9E10
{
    unsigned long long nId;                 // 0x00
    Bound_141075A70 tBound;                 // 0x08
};
struct Event141075A70
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_141075A70 tBound;                 // 0x10
};

__forceinline void CopyBound_141075A70(Bound_141075A70* pTo, const Bound_141075A70* pFrom)
{
    Value_1411A7F80* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416F4DA8;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the message: copies the id, then the bound held value and tail pointer, then sets the final vtable.
// 0x0000000141075A70
Event141075A70* sub_0000000141075A70(Event141075A70* pEvent, const Source1410F9E10* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    CopyBound_141075A70(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001416D07B8;
    return pEvent;
}
