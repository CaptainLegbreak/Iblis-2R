struct Payload_140BB2AB0
{
    void* aData[2];

    Payload_140BB2AB0(const Payload_140BB2AB0& other);   // 0x000000014005D040
};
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
extern void* g_00000001416A3A78[];   // 0x00000001416A3A78

struct Bound_140BF0EA0
{
    Payload_140BB2AB0 tFirst;               // 0x00
    char unk0x10[0x28 - 0x10];
    Payload_140BB2AB0 tSecond;              // 0x28
    char unk0x38[0x50 - 0x38];
    Payload_140BB2AB0 tThird;               // 0x50
    char unk0x60[0x78 - 0x60];
    Payload_1410B91F0 tFourth;              // 0x78
};
struct Event140BF0EA0
{
    void** pVTable;                         // 0x00
    Bound_140BF0EA0 tBound;                 // 0x08
};

__forceinline void CopyBound_140BF0EA0(Bound_140BF0EA0* pTo, const Bound_140BF0EA0* pFrom)
{
    new (&pTo->tFirst) Payload_140BB2AB0(pFrom->tFirst);
    new (&pTo->tSecond) Payload_140BB2AB0(pFrom->tSecond);
    new (&pTo->tThird) Payload_140BB2AB0(pFrom->tThird);
    new (&pTo->tFourth) Payload_1410B91F0(pFrom->tFourth);
}

// Constructor from the bound values: copies four payloads, then sets the final vtable.
// 0x0000000140BF0EA0
Event140BF0EA0* sub_0000000140BF0EA0(Event140BF0EA0* pEvent, const Bound_140BF0EA0* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    CopyBound_140BF0EA0(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001416A3A78;
    return pEvent;
}
