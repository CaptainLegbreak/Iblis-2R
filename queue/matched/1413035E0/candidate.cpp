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
extern void* g_0000000141715518[];   // 0x0000000141715518

struct Bound_1413035E0
{
    Payload_1412F4B00 tPayload;             // 0x00
    char unk0x10[0x28 - 0x10];
    void* pValue;                           // 0x28
};
struct Event1413035E0
{
    void** pVTable;                         // 0x00
    Bound_1413035E0 tBound;                     // 0x08
};

__forceinline void CopyBound_1413035E0(Bound_1413035E0* pTo, const Bound_1413035E0* pFrom)
{
    new (&pTo->tPayload) Payload_1412F4B00(pFrom->tPayload);
    pTo->pValue = pFrom->pValue;
}

// Copies the callable into pWhere: the payload through its copy helper and a value, then sets the final vtable.
// 0x00000001413035E0
Event1413035E0* sub_00000001413035E0(const Event1413035E0* pThis, Event1413035E0* pWhere)
{
    const Bound_1413035E0* pFrom = &pThis->tBound;
    pWhere->pVTable = g_000000014162B7F8;
    CopyBound_1413035E0(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_0000000141715518;
    return pWhere;
}
