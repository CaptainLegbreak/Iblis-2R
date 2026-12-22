extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417E2188[];   // 0x00000001417E2188
extern void* g_00000001417BDD68[];   // 0x00000001417BDD68

struct Value_14122C7F0
{
    void MergeFrom(const Value_14122C7F0* pOther);   // 0x000000014122C7F0

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};

struct Bound_1410F9E10
{
    Value_14122C7F0 tValue;                 // 0x00
    char unk0x18[0x28 - 0x18];
    void* pTail;                            // 0x28
};
struct Source1410F9E10
{
    unsigned long long nId;                 // 0x00
    Bound_1410F9E10 tBound;                 // 0x08
};
struct Event1410F9E10
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_1410F9E10 tBound;                 // 0x10
};

__forceinline void CopyBound_1410F9E10(Bound_1410F9E10* pTo, const Bound_1410F9E10* pFrom)
{
    Value_14122C7F0* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417E2188;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the message: copies the id, then the bound held value and tail pointer, then sets the final vtable.
// 0x00000001410F9E10
Event1410F9E10* sub_00000001410F9E10(Event1410F9E10* pEvent, const Source1410F9E10* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    CopyBound_1410F9E10(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001417BDD68;
    return pEvent;
}
