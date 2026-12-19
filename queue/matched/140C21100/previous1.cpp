extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014178D3D8[];   // 0x000000014178D3D8

struct Pair_140C21100
{
    void* p0;
    void* p8;
};

// An optional int: the value is copied only when present.
struct OptionalInt_140C21100
{
    union
    {
        char cEmpty;
        int nValue;                 // 0x00
    };
    bool bHasValue;                 // 0x04

    OptionalInt_140C21100(const OptionalInt_140C21100& other)
        : bHasValue(other.bHasValue)
    {
        if (bHasValue)
            nValue = other.nValue;
    }
};

struct Bound_140C21100
{
    Pair_140C21100 tFirst;          // 0x00
    Pair_140C21100 tSecond;         // 0x10
    void* pValue;                   // 0x20
    bool bFlag28;                   // 0x28
    bool bFlag29;                   // 0x29
    OptionalInt_140C21100 tOption;  // 0x2C
    void* pContext;                 // 0x38
};

struct Callable_140C21100
{
    void** pVtbl;                   // 0x00
    Bound_140C21100 tBound;         // 0x08
};

typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

// Copies the callable into the given storage.
// 0x0000000140C21100
Callable_140C21100* sub_0000000140C21100(const Callable_140C21100* pThis, Callable_140C21100* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tBound) Bound_140C21100(pThis->tBound);
    pWhere->pVtbl = g_000000014178D3D8;
    return pWhere;
}
