struct Payload_1402A5F60
{
    void* aData[0xB8 / 8];

    Payload_1402A5F60(Payload_1402A5F60&& other);   // 0x00000001402A5050
};
struct Member_140C9FA00
{
    void* aData[0x10 / 8];

    Member_140C9FA00(Member_140C9FA00&& other);   // 0x0000000140C9FA00
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417936A0[];   // 0x00000001417936A0

struct Bound_140C9FE60
{
    Payload_1402A5F60 tPayload0;            // 0x00
    Member_140C9FA00 tMemberB8;             // 0xB8
};
struct Event140C9FE60
{
    void** pVTable;                         // 0x00
    Bound_140C9FE60 tBound;                     // 0x08
};

__forceinline void MoveBound_140C9FE60(Bound_140C9FE60* pTo, Bound_140C9FE60* pFrom)
{
    new (&pTo->tPayload0) Payload_1402A5F60(static_cast<Payload_1402A5F60&&>(pFrom->tPayload0));
    new (&pTo->tMemberB8) Member_140C9FA00(static_cast<Member_140C9FA00&&>(pFrom->tMemberB8));
}

// Moves the callable into pWhere: the payload and the member through their move constructors, then sets the final vtable.
// 0x0000000140C9FE60
Event140C9FE60* sub_0000000140C9FE60(Event140C9FE60* pThis, Event140C9FE60* pWhere)
{
    Bound_140C9FE60* pFrom = &pThis->tBound;
    pWhere->pVTable = g_0000000141717548;
    MoveBound_140C9FE60(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_00000001417936A0;
    return pWhere;
}
