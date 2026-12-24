typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141713660[];   // 0x0000000141713660

struct Payload_1412F4920
{
    void* aData[2];

    Payload_1412F4920(const Payload_1412F4920& other);   // 0x0000000141382E10
};

struct Captures_1412F4920
{
    void* pValue;                   // 0x08
    Payload_1412F4920 tPayload;            // 0x10
};

struct Callable_1412F4920
{
    void** pVtbl;
    Captures_1412F4920 tCaptures;
};

// 0x00000001412F4920
Callable_1412F4920* sub_00000001412F4920(const Callable_1412F4920* pThis, Callable_1412F4920* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_1412F4920(pThis->tCaptures);
    pWhere->pVtbl = g_0000000141713660;
    return pWhere;
}
