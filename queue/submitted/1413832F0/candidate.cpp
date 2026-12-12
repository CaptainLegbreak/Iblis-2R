typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001418002C8[];   // 0x00000001418002C8

struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};

struct Captures_1413832F0
{
    void* pValue;                   // 0x08
    Payload_1413832F0 tPayload;            // 0x10
};

struct Callable_1413832F0
{
    void** pVtbl;
    Captures_1413832F0 tCaptures;
};

// 0x00000001413832F0
Callable_1413832F0* sub_00000001413832F0(const Callable_1413832F0* pThis, Callable_1413832F0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_1413832F0(pThis->tCaptures);
    pWhere->pVtbl = g_00000001418002C8;
    return pWhere;
}
