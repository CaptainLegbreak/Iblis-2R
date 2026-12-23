struct sub_00000001411B3370_Msg;
sub_00000001411B3370_Msg* sub_00000001411B3370(sub_00000001411B3370_Msg* m, const sub_00000001411B3370_Msg* pFrom);   // 0x00000001411B3370
struct Payload_14113D830
{
    void* aData[2];

    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BDF70[];   // 0x00000001417BDF70

struct Bound_1410FC170
{
    Payload_14113D830 tHead;                // 0x00
    char unk0x10[0x28 - 0x10];
    char tBody[0x48];                       // 0x28
    unsigned long long nTail;               // 0x70
};
struct Source1410FC170
{
    unsigned long long nId;                 // 0x00
    Bound_1410FC170 tBound;                 // 0x08
};
struct Event1410FC170
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_1410FC170 tBound;                 // 0x10
};

__forceinline void CopyBound_1410FC170(Bound_1410FC170* pTo, const Bound_1410FC170* pFrom)
{
    new (&pTo->tHead) Payload_14113D830(pFrom->tHead);
    sub_00000001411B3370((sub_00000001411B3370_Msg*)pTo->tBody, (const sub_00000001411B3370_Msg*)pFrom->tBody);
    pTo->nTail = pFrom->nTail;
}

// Constructor from the message: copies the id, then the bound head, body and tail, then sets the final vtable.
// 0x00000001410FC170
Event1410FC170* sub_00000001410FC170(Event1410FC170* pEvent, const Source1410FC170* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    CopyBound_1410FC170(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001417BDF70;
    return pEvent;
}
