struct Payload_1405ED910
{
    char aData[0x28];
};
namespace String_000000014005D060
{
    Payload_1405ED910* String_000000014005D060(Payload_1405ED910* pTo, const Payload_1405ED910* pFrom);   // 0x000000014005D060
    // iblis: differs the target passes separate destination and source pointers (copy construction); the verified tree names this address as a one-argument constructor
}
extern char g_0000000141717B20[];   // 0x0000000141717B20
extern char g_000000014173AF88[];   // 0x000000014173AF88

struct DoubleBox_1405ED910 { double value; };
struct Bound_1405ED910
{
    Payload_1405ED910 tPayload0;            // 0x00
    double f28;                             // 0x28
    int n30;                                // 0x30
    char pad34[4];
};
struct Event_1405ED910
{
    void** pVTable;                         // 0x00
    Bound_1405ED910 tBound;                 // 0x08
};

__forceinline void CopyBound_1405ED910(Bound_1405ED910* pTo, const Bound_1405ED910* pFrom)
{
    String_000000014005D060::String_000000014005D060(&pTo->tPayload0, &pFrom->tPayload0);
    *reinterpret_cast<DoubleBox_1405ED910*>(&pTo->f28) = *reinterpret_cast<const DoubleBox_1405ED910*>(&pFrom->f28);
    pTo->n30 = pFrom->n30;
}

// Copies the callable into pWhere: the payload through its copy helper, a double and an int, then sets the final vtable.
// 0x00000001405ED910
Event_1405ED910* sub_00000001405ED910(const Event_1405ED910* pThis, Event_1405ED910* pWhere)
{
    const Bound_1405ED910* pFrom = &pThis->tBound;
    pWhere->pVTable = (void**)g_0000000141717B20;
    CopyBound_1405ED910(&pWhere->tBound, pFrom);
    pWhere->pVTable = (void**)g_000000014173AF88;
    return pWhere;
}
