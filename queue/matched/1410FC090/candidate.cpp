// Constructs a callable from its captures (a pointer, then a payload, an object copied with
// 0x1411B2BA0 and a trailing pointer): base vtable, captures copied, derived vtable.
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct Payload_14113D830
{
    void* aData[2];

    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BE0A0[];   // 0x00000001417BE0A0
struct Message_00000001411B2EE0
{
    Message_00000001411B2EE0(const Message_00000001411B2EE0& from);   // 0x00000001411B2BA0
};

struct Inner_00000001410FC090
{
    Payload_14113D830 tPayload;             // 0x00
    unsigned char pad10[0x18];
    unsigned char tSecond[0x40];            // 0x28
    void* pTail;                            // 0x68

    void CopyFrom(const Inner_00000001410FC090& tOther)
    {
        new (&tPayload) Payload_14113D830(tOther.tPayload);
        new (tSecond) Message_00000001411B2EE0(*(const Message_00000001411B2EE0*)tOther.tSecond);
        pTail = tOther.pTail;
    }
};

struct Captures_00000001410FC090
{
    void* pContext;                         // 0x00
    Inner_00000001410FC090 tInner;          // 0x08
};

struct Callable_00000001410FC090
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Captures_00000001410FC090 tCaptures;    // 0x08
};

// 0x00000001410FC090
Callable_00000001410FC090* sub_00000001410FC090(Callable_00000001410FC090* pThis, const Captures_00000001410FC090* pCaptures)
{
    pThis->pVtbl = g_0000000141717548;
    pThis->tCaptures.pContext = pCaptures->pContext;
    pThis->tCaptures.tInner.CopyFrom(pCaptures->tInner);
    pThis->pVtbl = g_00000001417BE0A0;
    return pThis;
}
