// 0x0000000141077AA0  lane 2r-djd1
// The virtual copy of a callable: base vtable, captures copied, derived vtable.
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D09F0[];   // 0x00000001416D09F0
struct Message_000000014112DBF0
{
    Message_000000014112DBF0(const Message_000000014112DBF0& from);   // 0x000000014112D450
};

struct Second_141077AA0
{
    unsigned char aData[0x40];

    Second_141077AA0(const Second_141077AA0& other) { new (this) Message_000000014112DBF0(*(const Message_000000014112DBF0*)(&other)); }
};

struct Captures_141077AA0
{
    Payload_1412F4B00 tPayload;             // 0x00
    unsigned char pad10[0x18];
    Second_141077AA0 tSecond;               // 0x28
    void* pExtra;                           // 0x68

    Captures_141077AA0(const Captures_141077AA0& other)
        : tPayload(other.tPayload), tSecond(other.tSecond), pExtra(other.pExtra) {}
};

struct Callable_0000000141077AA0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pContext;                         // 0x08
    Captures_141077AA0 tCaptures;           // 0x10
};

// 0x0000000141077AA0
Callable_0000000141077AA0* sub_0000000141077AA0(const Callable_0000000141077AA0* pThis, Callable_0000000141077AA0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    new (&pWhere->tCaptures) Captures_141077AA0(pThis->tCaptures);
    pWhere->pVtbl = g_00000001416D09F0;
    return pWhere;
}
