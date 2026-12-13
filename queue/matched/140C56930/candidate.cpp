struct Payload_14113D830
{
    void* aData[2];

    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};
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
extern void* g_000000014178FF58[];   // 0x000000014178FF58

struct Bound_140C56930
{
    Payload_140C2D9A0 tFirst;               // 0x00
    char unk0x10[0x28 - 0x10];
    Payload_14113D830 tSecond;              // 0x28
};
struct Event140C56930
{
    void** pVTable;                         // 0x00
    Bound_140C56930 tBound;                 // 0x08
};

__forceinline void CopyBound_140C56930(Bound_140C56930* pTo, const Bound_140C56930* pFrom)
{
    new (&pTo->tFirst) Payload_140C2D9A0(pFrom->tFirst);
    new (&pTo->tSecond) Payload_14113D830(pFrom->tSecond);
}

// Copies the callable into pWhere: both captured objects through their copy helpers, then sets the final vtable.
// 0x0000000140C56930
Event140C56930* sub_0000000140C56930(const Event140C56930* pThis, Event140C56930* pWhere)
{
    const Bound_140C56930* pFrom = &pThis->tBound;
    pWhere->pVTable = g_0000000141717548;
    CopyBound_140C56930(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_000000014178FF58;
    return pWhere;
}
