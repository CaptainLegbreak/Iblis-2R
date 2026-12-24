typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141713A10[];   // 0x0000000141713A10

struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};

struct Captures_1412F4B00
{
    void* pValue;                   // 0x08
    Payload_1412F4B00 tPayload;            // 0x10
};

struct Callable_1412F4B00
{
    void** pVtbl;
    Captures_1412F4B00 tCaptures;
};

// 0x00000001412F4B00
Callable_1412F4B00* sub_00000001412F4B00(const Callable_1412F4B00* pThis, Callable_1412F4B00* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_1412F4B00(pThis->tCaptures);
    pWhere->pVtbl = g_0000000141713A10;
    return pWhere;
}
