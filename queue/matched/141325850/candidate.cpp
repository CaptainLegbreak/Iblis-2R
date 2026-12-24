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
extern void* g_0000000141717698[];   // 0x0000000141717698

struct Bound_141325850
{
    Payload_1412F4B00 tPayload;             // 0x00
    char unk0x10[0x28 - 0x10];
    void* pValue;                           // 0x28
};
struct Event141325850
{
    void** pVTable;                         // 0x00
    Bound_141325850 tBound;                     // 0x08
};

__forceinline void CopyBound_141325850(Bound_141325850* pTo, const Bound_141325850* pFrom)
{
    new (&pTo->tPayload) Payload_1412F4B00(pFrom->tPayload);
    pTo->pValue = pFrom->pValue;
}

// Copies the callable into pWhere: the payload through its copy helper and a value, then sets the final vtable.
// 0x0000000141325850
Event141325850* sub_0000000141325850(const Event141325850* pThis, Event141325850* pWhere)
{
    const Bound_141325850* pFrom = &pThis->tBound;
    pWhere->pVTable = g_000000014162B7F8;
    CopyBound_141325850(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_0000000141717698;
    return pWhere;
}
