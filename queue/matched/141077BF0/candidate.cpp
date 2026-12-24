// Constructs a callable from its captures (a pointer, then a payload, an object copied with
// 0x14112E4E0 and a trailing pointer): base vtable, captures copied, derived vtable.
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct Payload_1410B91F0
{
    void* aData[2];

    Payload_1410B91F0(const Payload_1410B91F0& other);   // 0x00000001400660D0
};

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D0A50[];   // 0x00000001416D0A50
struct Message_000000014112E820
{
    Message_000000014112E820(const Message_000000014112E820& from);   // 0x000000014112E4E0
};

struct Inner_0000000141077BF0
{
    Payload_1410B91F0 tPayload;             // 0x00
    unsigned char pad10[0x18];
    unsigned char tSecond[0x40];            // 0x28
    void* pTail;                            // 0x68

    void CopyFrom(const Inner_0000000141077BF0& tOther)
    {
        new (&tPayload) Payload_1410B91F0(tOther.tPayload);
        new (tSecond) Message_000000014112E820(*(const Message_000000014112E820*)tOther.tSecond);
        pTail = tOther.pTail;
    }
};

struct Captures_0000000141077BF0
{
    void* pContext;                         // 0x00
    Inner_0000000141077BF0 tInner;          // 0x08
};

struct Callable_0000000141077BF0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Captures_0000000141077BF0 tCaptures;    // 0x08
};

// 0x0000000141077BF0
Callable_0000000141077BF0* sub_0000000141077BF0(Callable_0000000141077BF0* pThis, const Captures_0000000141077BF0* pCaptures)
{
    pThis->pVtbl = g_000000014162B7F8;
    pThis->tCaptures.pContext = pCaptures->pContext;
    pThis->tCaptures.tInner.CopyFrom(pCaptures->tInner);
    pThis->pVtbl = g_00000001416D0A50;
    return pThis;
}
