typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141802938[];   // 0x0000000141802938

struct Payload_141396B50
{
    void* aData[2];

    Payload_141396B50(const Payload_141396B50& other);   // 0x000000014005D060
};

struct Captures_141396B50
{
    void* pValue;                   // 0x08
    Payload_141396B50 tPayload;            // 0x10
};

struct Callable_141396B50
{
    void** pVtbl;
    Captures_141396B50 tCaptures;
};

// 0x0000000141396B50
Callable_141396B50* sub_0000000141396B50(const Callable_141396B50* pThis, Callable_141396B50* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_141396B50(pThis->tCaptures);
    pWhere->pVtbl = g_0000000141802938;
    return pWhere;
}
