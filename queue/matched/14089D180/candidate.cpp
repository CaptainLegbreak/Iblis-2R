#include <new>

struct Payload_14025E1B0
{
    void* aData[0xB8 / 8];

    Payload_14025E1B0(Payload_14025E1B0&& other);   // 0x000000014025D300
};
typedef unsigned long long size_t;
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014166F580[];   // 0x000000014166F580

struct Bound_14089D180
{
    Payload_14025E1B0 tPayload0;            // 0x00
    int nB8;                                // 0xB8
    bool bBC;                               // 0xBC
};
struct Event14089D180
{
    void** pVTable;                         // 0x00
    Bound_14089D180 tBound;                     // 0x08
};

__forceinline void MoveBound_14089D180(Bound_14089D180* pTo, Bound_14089D180* pFrom)
{
    new (&pTo->tPayload0) Payload_14025E1B0(static_cast<Payload_14025E1B0&&>(pFrom->tPayload0));
    pTo->nB8 = pFrom->nB8;
    pTo->bBC = pFrom->bBC;
}

// Constructor that moves from the source: the payload through its move constructor, an int and a flag, then sets the final vtable.
// 0x000000014089D180
Event14089D180* sub_000000014089D180(Event14089D180* pEvent, Bound_14089D180* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    MoveBound_14089D180(&pEvent->tBound, pSource);
    pEvent->pVTable = g_000000014166F580;
    return pEvent;
}
