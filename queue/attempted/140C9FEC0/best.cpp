// The virtual copy of a callable: base vtable, the captures through their copy constructor, derived vtable.
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417936A0[];   // 0x00000001417936A0
void sub_0000000140111C30(void* pTo, const void* pFrom);   // 0x0000000140111C30
void sub_0000000140C9C730(void* pTo, const void* pFrom);   // 0x0000000140C9C730

struct Captures_140C9FEC0
{
    unsigned char aFirst[0xB8];   // 0x08
    unsigned char aSecond[0x10];   // 0xC0

    Captures_140C9FEC0(const Captures_140C9FEC0& other)
    {
        sub_0000000140111C30(aFirst, other.aFirst);
        sub_0000000140C9C730(aSecond, other.aSecond);
    }
};

struct Callable_0000000140C9FEC0
{
    void** pVtbl;
    Captures_140C9FEC0 tCaptures;
};

// 0x0000000140C9FEC0
Callable_0000000140C9FEC0* sub_0000000140C9FEC0(const Callable_0000000140C9FEC0* pThis, Callable_0000000140C9FEC0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_140C9FEC0(pThis->tCaptures);
    pWhere->pVtbl = g_00000001417936A0;
    return pWhere;
}
