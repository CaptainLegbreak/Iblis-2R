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
extern void* g_00000001417BE518[];   // 0x00000001417BE518

struct Bound_141102A50
{
    Payload_140C2D9A0 tFirst;               // 0x00
    char unk0x10[0x28 - 0x10];
    Payload_140C2D9A0 tSecond;              // 0x28
    char unk0x38[0x50 - 0x38];
    Payload_140C2D9A0 tThird;               // 0x50
    char unk0x60[0x78 - 0x60];
    int nValue;                             // 0x78
    char unk0x7C[0x80 - 0x7C];
    Payload_140C2D9A0 tFourth;              // 0x80
};
struct Source_141102A50
{
    unsigned long long nId;                 // 0x00
    Bound_141102A50 tBound;                 // 0x08
};
struct Event141102A50
{
    void** pVTable;                         // 0x00
    unsigned long long nId;                 // 0x08
    Bound_141102A50 tBound;                 // 0x10
};

__forceinline void CopyBound_141102A50(Bound_141102A50* pTo, const Bound_141102A50* pFrom)
{
    new (&pTo->tFirst) Payload_140C2D9A0(pFrom->tFirst);
    new (&pTo->tSecond) Payload_140C2D9A0(pFrom->tSecond);
    new (&pTo->tThird) Payload_140C2D9A0(pFrom->tThird);
    pTo->nValue = pFrom->nValue;
    new (&pTo->tFourth) Payload_140C2D9A0(pFrom->tFourth);
}

// Constructor from the source: copies the id, three payloads, a value and a fourth payload, then sets the final vtable.
// 0x0000000141102A50
Event141102A50* sub_0000000141102A50(Event141102A50* pEvent, const Source_141102A50* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->nId = pSource->nId;
    CopyBound_141102A50(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001417BE518;
    return pEvent;
}
