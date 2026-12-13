typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FF898[];   // 0x00000001417FF898

struct Payload_141377140
{
    void* aData[2];

    Payload_141377140(const Payload_141377140& other);   // 0x000000014005D060
};

struct Captures_141377140
{
    void* pValue;                   // 0x08
    Payload_141377140 tPayload;            // 0x10
};

struct Callable_141377140
{
    void** pVtbl;
    Captures_141377140 tCaptures;
};

// 0x0000000141377140
Callable_141377140* sub_0000000141377140(const Callable_141377140* pThis, Callable_141377140* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_141377140(pThis->tCaptures);
    pWhere->pVtbl = g_00000001417FF898;
    return pWhere;
}
