// 0x00000001410777C0  lane 2r-djd1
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
extern void* g_00000001416D0A50[];   // 0x00000001416D0A50
struct Message_000000014112E820
{
    Message_000000014112E820(const Message_000000014112E820& from);   // 0x000000014112E4E0
};

struct Second_1410777C0
{
    unsigned char aData[0x40];

    Second_1410777C0(const Second_1410777C0& other) { new (this) Message_000000014112E820(*(const Message_000000014112E820*)(&other)); }
};

struct Captures_1410777C0
{
    Payload_1412F4B00 tPayload;             // 0x00
    unsigned char pad10[0x18];
    Second_1410777C0 tSecond;               // 0x28
    void* pExtra;                           // 0x68

    Captures_1410777C0(const Captures_1410777C0& other)
        : tPayload(other.tPayload), tSecond(other.tSecond), pExtra(other.pExtra) {}
};

struct Callable_00000001410777C0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pContext;                         // 0x08
    Captures_1410777C0 tCaptures;           // 0x10
};

// 0x00000001410777C0
Callable_00000001410777C0* sub_00000001410777C0(const Callable_00000001410777C0* pThis, Callable_00000001410777C0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    new (&pWhere->tCaptures) Captures_1410777C0(pThis->tCaptures);
    pWhere->pVtbl = g_00000001416D0A50;
    return pWhere;
}
