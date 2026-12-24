struct Payload_140BB2AB0
{
    void* aData[2];

    Payload_140BB2AB0(const Payload_140BB2AB0& other);   // 0x000000014005D040
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141716838[];   // 0x0000000141716838

struct Bound_141321450
{
    Payload_140BB2AB0 tFirst;               // 0x00
    char unk0x10[0x28 - 0x10];
    Payload_140BB2AB0 tSecond;              // 0x28
    char unk0x38[0x50 - 0x38];
    void* pKey;                             // 0x50
    void* pObject;                          // 0x58
    void* pRep;                             // 0x60
    void* pTail;                            // 0x68
};
struct Event141321450
{
    void** pVTable;                         // 0x00
    Bound_141321450 tBound;                 // 0x08
};

__forceinline void MoveBound_141321450(Bound_141321450* pTo, Bound_141321450* pFrom)
{
    new (&pTo->tFirst) Payload_140BB2AB0(pFrom->tFirst);
    new (&pTo->tSecond) Payload_140BB2AB0(pFrom->tSecond);
    pTo->pKey = pFrom->pKey;
    pTo->pObject = pFrom->pObject;
    pTo->pRep = pFrom->pRep;
    pFrom->pObject = nullptr;
    pFrom->pRep = nullptr;
    pTo->pTail = pFrom->pTail;
}

// Constructor that takes the bound values over: copies the two payloads and key, moves the shared pointer out of the source, copies the tail, then sets the final vtable.
// 0x0000000141321450
Event141321450* sub_0000000141321450(Event141321450* pEvent, Bound_141321450* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    MoveBound_141321450(&pEvent->tBound, pSource);
    pEvent->pVTable = g_0000000141716838;
    return pEvent;
}
