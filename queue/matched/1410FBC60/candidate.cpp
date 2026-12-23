// 0x00000001410FBC60  lane 2r-djd1
// The virtual copy of a callable: base vtable, captures copied, derived vtable.
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BE0A0[];   // 0x00000001417BE0A0
struct Message_00000001411B2EE0
{
    Message_00000001411B2EE0(const Message_00000001411B2EE0& from);   // 0x00000001411B2BA0
};

struct Second_1410FBC60
{
    unsigned char aData[0x40];

    Second_1410FBC60(const Second_1410FBC60& other) { new (this) Message_00000001411B2EE0(*(const Message_00000001411B2EE0*)(&other)); }
};

struct Captures_1410FBC60
{
    Payload_1413832F0 tPayload;             // 0x00
    unsigned char pad10[0x18];
    Second_1410FBC60 tSecond;               // 0x28
    void* pExtra;                           // 0x68

    Captures_1410FBC60(const Captures_1410FBC60& other)
        : tPayload(other.tPayload), tSecond(other.tSecond), pExtra(other.pExtra) {}
};

struct Callable_00000001410FBC60
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pContext;                         // 0x08
    Captures_1410FBC60 tCaptures;           // 0x10
};

// 0x00000001410FBC60
Callable_00000001410FBC60* sub_00000001410FBC60(const Callable_00000001410FBC60* pThis, Callable_00000001410FBC60* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    new (&pWhere->tCaptures) Captures_1410FBC60(pThis->tCaptures);
    pWhere->pVtbl = g_00000001417BE0A0;
    return pWhere;
}
