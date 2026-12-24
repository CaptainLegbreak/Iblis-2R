// The virtual copy of a callable: base vtable, the captures through their copy constructor, derived vtable.
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A3B98[];   // 0x00000001416A3B98

struct Payload_140BB2AB0
{
    void* aData[2];

    Payload_140BB2AB0(const Payload_140BB2AB0& other);   // 0x000000014005D040
};

struct Captures_140BF07B0
{
    void* pOwner;   // 0x08
    bool bFlag;   // 0x10
    unsigned char pad11[7];
    int nValue;   // 0x18
    Payload_140BB2AB0 tPayload;   // 0x20
    unsigned char pad[0x48 - 0x30];
    void* pExtra;   // 0x48

    Captures_140BF07B0(const Captures_140BF07B0& other)
        : pOwner(other.pOwner), bFlag(other.bFlag), nValue(other.nValue), tPayload(other.tPayload), pExtra(other.pExtra) {}
};

struct Callable_0000000140BF07B0
{
    void** pVtbl;
    Captures_140BF07B0 tCaptures;
};

// 0x0000000140BF07B0
Callable_0000000140BF07B0* sub_0000000140BF07B0(const Callable_0000000140BF07B0* pThis, Callable_0000000140BF07B0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_140BF07B0(pThis->tCaptures);
    pWhere->pVtbl = g_00000001416A3B98;
    return pWhere;
}
