// Constructs the callable from its captures: base vtable (0x141717548), the three captures through their copy
// constructors, then the derived vtable.
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417909D0[];   // 0x00000001417909D0

struct Payload_140C2D9A0
{
    void* aData[2];

    Payload_140C2D9A0(const Payload_140C2D9A0& other);   // 0x000000014005D060
};

struct Payload_14113D830
{
    void* aData[2];

    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};

struct Captures_140C6C290
{
    Payload_140C2D9A0 tFirst;     // 0x00
    char pad10[0x18];
    Payload_140C2D9A0 tSecond;    // 0x28
    char pad38[0x18];
    Payload_14113D830 tThird;    // 0x50

    Captures_140C6C290(const Captures_140C6C290& other)
        : tFirst(other.tFirst), tSecond(other.tSecond), tThird(other.tThird)
    {
    }
};

struct Callable_140C6C290
{
    void** volatile pVtbl;           // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Captures_140C6C290 tCaptures;    // 0x08
};

// 0x0000000140C6C290
Callable_140C6C290* sub_0000000140C6C290(Callable_140C6C290* pThis, const Captures_140C6C290* pCaptures)
{
    pThis->pVtbl = g_0000000141717548;
    new (&pThis->tCaptures) Captures_140C6C290(*pCaptures);
    pThis->pVtbl = g_00000001417909D0;
    return pThis;
}
