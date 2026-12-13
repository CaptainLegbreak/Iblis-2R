extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141759740[];   // 0x0000000141759740
typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct Payload_1402A5F60
{
    char data[0xB8];

    Payload_1402A5F60(const Payload_1402A5F60& other);   // 0x0000000140111C30
};

struct Second_1408544D0
{
    char data[0x18];

    Second_1408544D0(const Second_1408544D0& other);   // 0x0000000140851700
};

struct Bound_1408544D0
{
    Payload_1402A5F60 tPayload;             // 0x00
    Second_1408544D0 tSecond;               // 0xB8
    int nArg;                               // 0xD0
};

struct Callable_1408544D0
{
    void** pVtbl;                           // 0x00
    Bound_1408544D0 tBound;                 // 0x08
};

__forceinline void CopyBound_1408544D0(Bound_1408544D0* pTo, const Bound_1408544D0* pFrom)
{
    new (&pTo->tPayload) Payload_1402A5F60(pFrom->tPayload);
    new (&pTo->tSecond) Second_1408544D0(pFrom->tSecond);
    pTo->nArg = pFrom->nArg;
}

// Copies the callable into pWhere: the bound payload, second object and int.
// 0x00000001408544D0
Callable_1408544D0* sub_00000001408544D0(const Callable_1408544D0* pThis, Callable_1408544D0* pWhere)
{
    const Bound_1408544D0* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_0000000141717548;
    CopyBound_1408544D0(&pWhere->tBound, pFrom);
    pWhere->pVtbl = g_0000000141759740;
    return pWhere;
}
