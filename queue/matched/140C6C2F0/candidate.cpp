struct Payload_140C2D9A0
{
    void* aData[2];

    Payload_140C2D9A0(const Payload_140C2D9A0& other);   // 0x000000014005D060
};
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
extern void* g_0000000141790850[];   // 0x0000000141790850

struct Bound_140C6C2F0
{
    Payload_140C2D9A0 tFirst;               // 0x00
    char unk0x10[0x28 - 0x10];
    Payload_140C2D9A0 tSecond;              // 0x28
    char unk0x38[0x50 - 0x38];
    Payload_140C2D9A0 tThird;               // 0x50
    char unk0x60[0x78 - 0x60];
    Payload_14113D830 tFourth;              // 0x78
};
struct Event140C6C2F0
{
    void** pVTable;                         // 0x00
    Bound_140C6C2F0 tBound;                 // 0x08
};

__forceinline void CopyBound_140C6C2F0(Bound_140C6C2F0* pTo, const Bound_140C6C2F0* pFrom)
{
    new (&pTo->tFirst) Payload_140C2D9A0(pFrom->tFirst);
    new (&pTo->tSecond) Payload_140C2D9A0(pFrom->tSecond);
    new (&pTo->tThird) Payload_140C2D9A0(pFrom->tThird);
    new (&pTo->tFourth) Payload_14113D830(pFrom->tFourth);
}

// Constructor from the bound values: copies four payloads, then sets the final vtable.
// 0x0000000140C6C2F0
Event140C6C2F0* sub_0000000140C6C2F0(Event140C6C2F0* pEvent, const Bound_140C6C2F0* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    CopyBound_140C6C2F0(&pEvent->tBound, pSource);
    pEvent->pVTable = g_0000000141790850;
    return pEvent;
}
