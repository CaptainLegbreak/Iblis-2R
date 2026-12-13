// The virtual copy of a callable capturing two objects: base vtable, the captures through their copy constructors,
// derived vtable.
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014178FF58[];   // 0x000000014178FF58

struct Payload_140C2D9A0
{
    void* aData[2];

    Payload_140C2D9A0(const Payload_140C2D9A0& other);   // 0x000000014005D060
};

struct Second_140C56930
{
    void* aData[1];

    Second_140C56930(const Second_140C56930& other);   // 0x000000014006B8F0
};

struct Captures_140C56930
{
    Payload_140C2D9A0 tFirst;   // 0x08
    unsigned char pad[0x28 - sizeof(Payload_140C2D9A0)];
    Second_140C56930 tSecond;   // 0x30

    Captures_140C56930(const Captures_140C56930& other) : tFirst(other.tFirst), tSecond(other.tSecond) {}
};

struct Callable_0000000140C56930
{
    void** pVtbl;
    Captures_140C56930 tCaptures;
};

// 0x0000000140C56930
Callable_0000000140C56930* sub_0000000140C56930(const Callable_0000000140C56930* pThis, Callable_0000000140C56930* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_140C56930(pThis->tCaptures);
    pWhere->pVtbl = g_000000014178FF58;
    return pWhere;
}
