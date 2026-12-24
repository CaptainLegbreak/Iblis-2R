struct Payload_140BB2AB0
{
    void* aData[2];

    Payload_140BB2AB0(const Payload_140BB2AB0& other);   // 0x000000014005D040
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A31F0[];   // 0x00000001416A31F0

struct Bound_140BE5320
{
    Payload_140BB2AB0 tFirst;               // 0x00
    char unk0x10[0x28 - 0x10];
    int nValue;                             // 0x28
    Payload_140BB2AB0 tSecond;              // 0x30
    char unk0x40[0x60 - 0x40];
    void* pTail;                            // 0x60
};
struct Source140C60730
{
    unsigned long long nId;                 // 0x00
    Bound_140BE5320 tBound;                 // 0x08
};
struct Event140BE5320
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_140BE5320 tBound;                 // 0x10
};

__forceinline void CopyBound_140BE5320(Bound_140BE5320* pTo, const Bound_140BE5320* pFrom)
{
    new (&pTo->tFirst) Payload_140BB2AB0(pFrom->tFirst);
    pTo->nValue = pFrom->nValue;
    new (&pTo->tSecond) Payload_140BB2AB0(pFrom->tSecond);
    pTo->pTail = pFrom->pTail;
}

// Constructor from the message: copies the id, then the bound payloads, value and tail, then sets the final vtable.
// 0x0000000140BE5320
Event140BE5320* sub_0000000140BE5320(Event140BE5320* pEvent, const Source140C60730* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->nId = pSource->nId;
    CopyBound_140BE5320(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001416A31F0;
    return pEvent;
}
