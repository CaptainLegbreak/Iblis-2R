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
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014175C778[];   // 0x000000014175C778

struct Bound_14090E7A0
{
    Payload_1402A5F00 tPayload0;            // 0x00
    int nB8;                                // 0xB8
    bool bBC;                               // 0xBC
};
struct Event14090E7A0
{
    void** pVTable;                         // 0x00
    Bound_14090E7A0 tBound;                     // 0x08
};

__forceinline void MoveBound_14090E7A0(Bound_14090E7A0* pTo, Bound_14090E7A0* pFrom)
{
    new (&pTo->tPayload0) Payload_1402A5F00(static_cast<Payload_1402A5F00&&>(pFrom->tPayload0));
    pTo->nB8 = pFrom->nB8;
    pTo->bBC = pFrom->bBC;
}

// Constructor that moves from the source: the payload through its move constructor, an int and a flag, then sets the final vtable.
// 0x000000014090E7A0
Event14090E7A0* sub_000000014090E7A0(Event14090E7A0* pEvent, Bound_14090E7A0* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    MoveBound_14090E7A0(&pEvent->tBound, pSource);
    pEvent->pVTable = g_000000014175C778;
    return pEvent;
}
