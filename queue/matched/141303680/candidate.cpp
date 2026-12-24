struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001417155D0[];   // 0x00000001417155D0

struct Bound_141303680
{
    Payload_1412F4B00 tPayload;             // 0x00
    char unk0x10[0x28 - 0x10];
    void* p28;                              // 0x28
    void* p30;                              // 0x30
};
struct Event141303680
{
    void** pVTable;                         // 0x00
    Bound_141303680 tBound;                     // 0x08
};

__forceinline void CopyBound_141303680(Bound_141303680* pTo, const Bound_141303680* pFrom)
{
    new (&pTo->tPayload) Payload_1412F4B00(pFrom->tPayload);
    pTo->p28 = pFrom->p28;
    pTo->p30 = pFrom->p30;
}

// Copies the callable into pWhere: the payload through its copy helper and two values, then sets the final vtable.
// 0x0000000141303680
Event141303680* sub_0000000141303680(const Event141303680* pThis, Event141303680* pWhere)
{
    const Bound_141303680* pFrom = &pThis->tBound;
    pWhere->pVTable = g_000000014162B7F8;
    CopyBound_141303680(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_00000001417155D0;
    return pWhere;
}
