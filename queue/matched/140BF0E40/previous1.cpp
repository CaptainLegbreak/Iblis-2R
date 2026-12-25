// Constructs the callable from its captures: base vtable (0x14162B7F8), the three captures through their copy
// constructors, then the derived vtable.
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A3BF8[];   // 0x00000001416A3BF8

struct Payload_140BB2AB0
{
    void* aData[2];

    Payload_140BB2AB0(const Payload_140BB2AB0& other);   // 0x000000014005D040
};

struct Payload_1410B91F0
{
    void* aData[2];

    Payload_1410B91F0(const Payload_1410B91F0& other);   // 0x00000001400660D0
};

struct Captures_140BF0E40
{
    Payload_140BB2AB0 tFirst;     // 0x00
    char pad10[0x18];
    Payload_140BB2AB0 tSecond;    // 0x28
    char pad38[0x18];
    Payload_1410B91F0 tThird;    // 0x50

    Captures_140BF0E40(const Captures_140BF0E40& other)
        : tFirst(other.tFirst), tSecond(other.tSecond), tThird(other.tThird)
    {
    }
};

struct Callable_140BF0E40
{
    void** volatile pVtbl;           // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Captures_140BF0E40 tCaptures;    // 0x08
};

// 0x0000000140BF0E40
Callable_140BF0E40* sub_0000000140BF0E40(Callable_140BF0E40* pThis, const Captures_140BF0E40* pCaptures)
{
    pThis->pVtbl = g_000000014162B7F8;
    new (&pThis->tCaptures) Captures_140BF0E40(*pCaptures);
    pThis->pVtbl = g_00000001416A3BF8;
    return pThis;
}
