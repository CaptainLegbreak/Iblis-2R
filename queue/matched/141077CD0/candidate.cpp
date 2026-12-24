struct sub_000000014112ECB0_Msg;
sub_000000014112ECB0_Msg* sub_000000014112ECB0(sub_000000014112ECB0_Msg* m, const sub_000000014112ECB0_Msg* pFrom);   // 0x000000014112ECB0
struct Payload_1410B91F0
{
    void* aData[2];

    Payload_1410B91F0(const Payload_1410B91F0& other);   // 0x00000001400660D0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D0960[];   // 0x00000001416D0960

struct Bound_141077CD0
{
    Payload_1410B91F0 tHead;                // 0x00
    char unk0x10[0x28 - 0x10];
    char tBody[0x48];                       // 0x28
    unsigned long long nTail;               // 0x70
};
struct Source1410FC170
{
    unsigned long long nId;                 // 0x00
    Bound_141077CD0 tBound;                 // 0x08
};
struct Event141077CD0
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_141077CD0 tBound;                 // 0x10
};

__forceinline void CopyBound_141077CD0(Bound_141077CD0* pTo, const Bound_141077CD0* pFrom)
{
    new (&pTo->tHead) Payload_1410B91F0(pFrom->tHead);
    sub_000000014112ECB0((sub_000000014112ECB0_Msg*)pTo->tBody, (const sub_000000014112ECB0_Msg*)pFrom->tBody);
    pTo->nTail = pFrom->nTail;
}

// Constructor from the message: copies the id, then the bound head, body and tail, then sets the final vtable.
// 0x0000000141077CD0
Event141077CD0* sub_0000000141077CD0(Event141077CD0* pEvent, const Source1410FC170* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    CopyBound_141077CD0(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001416D0960;
    return pEvent;
}
