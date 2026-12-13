struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141804598[];   // 0x0000000141804598

struct Bound_1413B3BC0
{
    Payload_1413832F0 tPayload;             // 0x00
    char unk0x10[0x28 - 0x10];
    void* pValue;                           // 0x28
};
struct Event1413B3BC0
{
    void** pVTable;                         // 0x00
    Bound_1413B3BC0 tBound;                     // 0x08
};

__forceinline void CopyBound_1413B3BC0(Bound_1413B3BC0* pTo, const Bound_1413B3BC0* pFrom)
{
    new (&pTo->tPayload) Payload_1413832F0(pFrom->tPayload);
    pTo->pValue = pFrom->pValue;
}

// Copies the callable into pWhere: the payload through its copy helper and a value, then sets the final vtable.
// 0x00000001413B3BC0
Event1413B3BC0* sub_00000001413B3BC0(const Event1413B3BC0* pThis, Event1413B3BC0* pWhere)
{
    const Bound_1413B3BC0* pFrom = &pThis->tBound;
    pWhere->pVTable = g_0000000141717548;
    CopyBound_1413B3BC0(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_0000000141804598;
    return pWhere;
}
