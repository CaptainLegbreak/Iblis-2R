// The virtual copy of a callable: base vtable, the captures through their copy constructor, derived vtable.
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FA210[];   // 0x00000001417FA210

void sub_00000001400781C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400781C0

struct Value_14134ED40
{
    unsigned long long nValue;

    __forceinline Value_14134ED40(const Value_14134ED40& other) : nValue(1) { sub_00000001400781C0(&nValue, &other.nValue); }
};

struct Captures_14134ED40
{
    Value_14134ED40 tValue;                     // 0x08
    unsigned long long aUnk10[4];               // 0x10
    unsigned long long n30;                     // 0x30
    unsigned long long n38;                     // 0x38

    __forceinline Captures_14134ED40(const Captures_14134ED40& other) : tValue(other.tValue), n30(other.n30), n38(other.n38) {}
};

struct Callable_000000014134ED40
{
    void** pVtbl;
    Captures_14134ED40 tCaptures;
};

// 0x000000014134ED40
Callable_000000014134ED40* sub_000000014134ED40(const Callable_000000014134ED40* pThis, Callable_000000014134ED40* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_14134ED40(pThis->tCaptures);
    pWhere->pVtbl = g_00000001417FA210;
    return pWhere;
}
