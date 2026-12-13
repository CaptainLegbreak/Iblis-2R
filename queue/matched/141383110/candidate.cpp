typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FFFB8[];   // 0x00000001417FFFB8

struct Payload_141383110
{
    void* aData[2];

    Payload_141383110(const Payload_141383110& other);   // 0x0000000141411C30
};

struct Captures_141383110
{
    void* pValue;                   // 0x08
    Payload_141383110 tPayload;            // 0x10
};

struct Callable_141383110
{
    void** pVtbl;
    Captures_141383110 tCaptures;
};

// 0x0000000141383110
Callable_141383110* sub_0000000141383110(const Callable_141383110* pThis, Callable_141383110* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_141383110(pThis->tCaptures);
    pWhere->pVtbl = g_00000001417FFFB8;
    return pWhere;
}
