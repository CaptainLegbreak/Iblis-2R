struct Payload_140C2D9A0
{
    void* aData[2];

    Payload_140C2D9A0(const Payload_140C2D9A0& other);   // 0x000000014005D060
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001418036F8[];   // 0x00000001418036F8

struct Bound_1413B0C70
{
    Payload_140C2D9A0 tFirst;               // 0x00
    char unk0x10[0x28 - 0x10];
    Payload_140C2D9A0 tSecond;              // 0x28
    char unk0x38[0x50 - 0x38];
    void* pKey;                             // 0x50
    void* pObject;                          // 0x58
    void* pRep;                             // 0x60
    void* pTail;                            // 0x68
};
struct Event1413B0C70
{
    void** pVTable;                         // 0x00
    Bound_1413B0C70 tBound;                 // 0x08
};

__forceinline void MoveBound_1413B0C70(Bound_1413B0C70* pTo, Bound_1413B0C70* pFrom)
{
    new (&pTo->tFirst) Payload_140C2D9A0(pFrom->tFirst);
    new (&pTo->tSecond) Payload_140C2D9A0(pFrom->tSecond);
    pTo->pKey = pFrom->pKey;
    pTo->pObject = pFrom->pObject;
    pTo->pRep = pFrom->pRep;
    pFrom->pObject = nullptr;
    pFrom->pRep = nullptr;
    pTo->pTail = pFrom->pTail;
}

// Constructor that takes the bound values over: copies the two payloads and key, moves the shared pointer out of the source, copies the tail, then sets the final vtable.
// 0x00000001413B0C70
Event1413B0C70* sub_00000001413B0C70(Event1413B0C70* pEvent, Bound_1413B0C70* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    MoveBound_1413B0C70(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001418036F8;
    return pEvent;
}
