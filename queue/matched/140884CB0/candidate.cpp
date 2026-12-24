// Ported by tools/clone_port.py from the verified 0x00000001408E1EE0 (sub_00000001408E1EE0): the same code once relocations are masked.
#include <new>

struct Payload_14025E1B0
{
    void* aData[0xB8 / 8];

    Payload_14025E1B0(Payload_14025E1B0&& other);   // 0x000000014025D300
};
typedef unsigned long long size_t;
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_000000014166EC20[];   // 0x000000014166EC20

struct Bound_1408E1EE0
{
    Payload_14025E1B0 tPayload0;            // 0x00
    void* pB8;                              // 0xB8
};
struct Event1408E1EE0
{
    void** pVTable;                         // 0x00
    Bound_1408E1EE0 tBound;                     // 0x08
};

__forceinline void MoveBound_1408E1EE0(Bound_1408E1EE0* pTo, Bound_1408E1EE0* pFrom)
{
    new (&pTo->tPayload0) Payload_14025E1B0(static_cast<Payload_14025E1B0&&>(pFrom->tPayload0));
    pTo->pB8 = pFrom->pB8;
    pFrom->pB8 = nullptr;
}

// Constructor that moves from the source: the payload through its move constructor and an owned pointer (the source is cleared), then sets the final vtable.
// 0x0000000140884CB0
Event1408E1EE0* sub_0000000140884CB0(Event1408E1EE0* pEvent, Bound_1408E1EE0* pSource)
{
    pEvent->pVTable = (void**)g_000000014162BCF0;
    MoveBound_1408E1EE0(&pEvent->tBound, pSource);
    pEvent->pVTable = g_000000014166EC20;
    return pEvent;
}
