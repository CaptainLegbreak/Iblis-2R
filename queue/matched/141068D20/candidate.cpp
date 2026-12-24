unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
struct Message_141133000;
Message_141133000* sub_0000000141133000(Message_141133000* pThis, void* pArena);   // 0x0000000141133000
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D0030[];   // 0x00000001416D0030

struct Bound_141068D20
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    char tBody[0x60];                       // 0x28
    unsigned long long nTail;               // 0x88
};
struct Source1410ED000
{
    unsigned long long nId;                 // 0x00
    Bound_141068D20 tBound;                 // 0x08
};
struct Event141068D20
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_141068D20 tBound;                 // 0x10
};

__forceinline void CopyBound_141068D20(Bound_141068D20* pTo, const Bound_141068D20* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014007FF80(pCount, &pFrom->nValue);
    sub_0000000141133000((Message_141133000*)pTo->tBody, (void*)pFrom->tBody);
    pTo->nTail = pFrom->nTail;
}

// Constructor from the message: copies the id, then the bound count, body and tail, then sets the final vtable.
// 0x0000000141068D20
Event141068D20* sub_0000000141068D20(Event141068D20* pEvent, const Source1410ED000* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    CopyBound_141068D20(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001416D0030;
    return pEvent;
}
