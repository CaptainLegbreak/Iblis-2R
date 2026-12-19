// Ported by tools/clone_port.py from the verified 0x0000000140954BF0 (sub_0000000140954BF0): the same code once relocations are masked.
struct Payload_1402A5F00
{
    void* aData[0xB8 / 8];

    Payload_1402A5F00(Payload_1402A5F00&& other);   // 0x00000001402A5050
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717B20[];   // 0x0000000141717B20
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
extern void* g_000000014175BE10[];   // 0x000000014175BE10

struct Bound_140954BF0
{
    Payload_1402A5F00 tPayload0;            // 0x00
    void* pB8;                              // 0xB8
};
struct Event140954BF0
{
    void** pVTable;                         // 0x00
    Bound_140954BF0 tBound;                     // 0x08
};

__forceinline void MoveBound_140954BF0(Bound_140954BF0* pTo, Bound_140954BF0* pFrom)
{
    new (&pTo->tPayload0) Payload_1402A5F00(static_cast<Payload_1402A5F00&&>(pFrom->tPayload0));
    pTo->pB8 = pFrom->pB8;
    pFrom->pB8 = nullptr;
}

// Constructor that moves from the source: the payload through its move constructor and an owned pointer (the source is cleared), then sets the final vtable.
// 0x00000001408F60E0
Event140954BF0* sub_00000001408F60E0(Event140954BF0* pEvent, Bound_140954BF0* pSource)
{
    pEvent->pVTable = g_0000000141717B20;
    MoveBound_140954BF0(&pEvent->tBound, pSource);
    pEvent->pVTable = g_000000014175BE10;
    return pEvent;
}
