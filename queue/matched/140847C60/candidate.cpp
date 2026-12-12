typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141758EA0[];   // 0x0000000141758EA0

struct Payload_140847C60
{
    void* aData[2];

    Payload_140847C60(const Payload_140847C60& other);   // 0x00000001405ADE80
};

struct Captures_140847C60
{
    int nValue;                     // 0x08
    Payload_140847C60 tPayload;            // 0x10
};

struct Callable_140847C60
{
    void** pVtbl;
    Captures_140847C60 tCaptures;
};

// 0x0000000140847C60
Callable_140847C60* sub_0000000140847C60(const Callable_140847C60* pThis, Callable_140847C60* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_140847C60(pThis->tCaptures);
    pWhere->pVtbl = g_0000000141758EA0;
    return pWhere;
}
