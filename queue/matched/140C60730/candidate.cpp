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
extern void* g_0000000141790790[];   // 0x0000000141790790

struct Bound_140C60730
{
    Payload_140C2D9A0 tFirst;               // 0x00
    char unk0x10[0x28 - 0x10];
    int nValue;                             // 0x28
    Payload_140C2D9A0 tSecond;              // 0x30
    char unk0x40[0x60 - 0x40];
    void* pTail;                            // 0x60
};
struct Source140C60730
{
    unsigned long long nId;                 // 0x00
    Bound_140C60730 tBound;                 // 0x08
};
struct Event140C60730
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_140C60730 tBound;                 // 0x10
};

__forceinline void CopyBound_140C60730(Bound_140C60730* pTo, const Bound_140C60730* pFrom)
{
    new (&pTo->tFirst) Payload_140C2D9A0(pFrom->tFirst);
    pTo->nValue = pFrom->nValue;
    new (&pTo->tSecond) Payload_140C2D9A0(pFrom->tSecond);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the message: copies the id, then the bound payloads, value and tail, then sets the final vtable.
// 0x0000000140C60730
Event140C60730* sub_0000000140C60730(Event140C60730* pEvent, const Source140C60730* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    CopyBound_140C60730(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_0000000141790790;
    return pEvent;
}
