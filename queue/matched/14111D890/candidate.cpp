unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
struct Payload_140C2D9A0
{
    void* aData[2];

    Payload_140C2D9A0(const Payload_140C2D9A0& other);   // 0x000000014005D060
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF5E0[];   // 0x00000001417BF5E0

struct Bound_14111D890
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    Payload_140C2D9A0 tPayload;             // 0x28
    char unk0x38[0x50 - 0x38];
    void* pTail;                            // 0x50
};
struct Source14111D890
{
    unsigned long long nId;                 // 0x00
    Bound_14111D890 tBound;                 // 0x08
};
struct Event14111D890
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_14111D890 tBound;                 // 0x10
};

__forceinline void CopyBound_14111D890(Bound_14111D890* pTo, const Bound_14111D890* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014008F8C0(pCount, &pFrom->nValue);
    new (&pTo->tPayload) Payload_140C2D9A0(pFrom->tPayload);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the message: copies the id, then the bound count, payload and tail pointer, then sets the final vtable.
// 0x000000014111D890
Event14111D890* sub_000000014111D890(Event14111D890* pEvent, const Source14111D890* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    CopyBound_14111D890(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001417BF5E0;
    return pEvent;
}
