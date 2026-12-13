struct Payload_1402A5F60
{
    void* aData[0xB8 / 8];

    Payload_1402A5F60(const Payload_1402A5F60& other);   // 0x0000000140111C30
};
struct Member_140C9C730
{
    void* aData[0x10 / 8];

    Member_140C9C730(const Member_140C9C730& other);   // 0x0000000140C9C730
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417936A0[];   // 0x00000001417936A0

struct Bound_140C9FEC0
{
    Payload_1402A5F60 tPayload0;            // 0x00
    Member_140C9C730 tMemberB8;             // 0xB8
};
struct Event140C9FEC0
{
    void** pVTable;                         // 0x00
    Bound_140C9FEC0 tBound;                     // 0x08
};

__forceinline void CopyBound_140C9FEC0(Bound_140C9FEC0* pTo, const Bound_140C9FEC0* pFrom)
{
    new (&pTo->tPayload0) Payload_1402A5F60(pFrom->tPayload0);
    new (&pTo->tMemberB8) Member_140C9C730(pFrom->tMemberB8);
}

// Copies the callable into pWhere: the payload and the member through their copy constructors, then sets the final vtable.
// 0x0000000140C9FEC0
Event140C9FEC0* sub_0000000140C9FEC0(const Event140C9FEC0* pThis, Event140C9FEC0* pWhere)
{
    const Bound_140C9FEC0* pFrom = &pThis->tBound;
    pWhere->pVTable = g_0000000141717548;
    CopyBound_140C9FEC0(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_00000001417936A0;
    return pWhere;
}
