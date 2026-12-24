#include <new>

struct Payload_14025E210
{
    void* aData[0xB8 / 8];

    Payload_14025E210(const Payload_14025E210& other);   // 0x00000001400F2880
};
typedef unsigned long long size_t;
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014166F580[];   // 0x000000014166F580

struct Bound_14089CFC0
{
    Payload_14025E210 tPayload0;            // 0x00
    int nB8;                                // 0xB8
    bool bBC;                               // 0xBC
};
struct Event14089CFC0
{
    void** pVTable;                         // 0x00
    Bound_14089CFC0 tBound;                     // 0x08
};

__forceinline void CopyBound_14089CFC0(Bound_14089CFC0* pTo, const Bound_14089CFC0* pFrom)
{
    new (&pTo->tPayload0) Payload_14025E210(pFrom->tPayload0);
    pTo->nB8 = pFrom->nB8;
    pTo->bBC = pFrom->bBC;
}

// Copies the callable into pWhere: the payload through its copy constructor, an int and a flag, then sets the final vtable.
// 0x000000014089CFC0
Event14089CFC0* sub_000000014089CFC0(const Event14089CFC0* pThis, Event14089CFC0* pWhere)
{
    const Bound_14089CFC0* pFrom = &pThis->tBound;
    pWhere->pVTable = g_000000014162B7F8;
    CopyBound_14089CFC0(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_000000014166F580;
    return pWhere;
}
