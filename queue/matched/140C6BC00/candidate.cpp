// The virtual copy of a callable: base vtable, the captures through their copy constructor, derived vtable.
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141790970[];   // 0x0000000141790970

struct Payload_140C2D9A0
{
    void* aData[2];

    Payload_140C2D9A0(const Payload_140C2D9A0& other);   // 0x000000014005D060
};

struct Captures_140C6BC00
{
    void* pOwner;   // 0x08
    bool bFlag;   // 0x10
    unsigned char pad11[7];
    int nValue;   // 0x18
    Payload_140C2D9A0 tPayload;   // 0x20
    unsigned char pad[0x48 - 0x30];
    void* pExtra;   // 0x48

    Captures_140C6BC00(const Captures_140C6BC00& other)
        : pOwner(other.pOwner), bFlag(other.bFlag), nValue(other.nValue), tPayload(other.tPayload), pExtra(other.pExtra) {}
};

struct Callable_0000000140C6BC00
{
    void** pVtbl;
    Captures_140C6BC00 tCaptures;
};

// 0x0000000140C6BC00
Callable_0000000140C6BC00* sub_0000000140C6BC00(const Callable_0000000140C6BC00* pThis, Callable_0000000140C6BC00* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_140C6BC00(pThis->tCaptures);
    pWhere->pVtbl = g_0000000141790970;
    return pWhere;
}
