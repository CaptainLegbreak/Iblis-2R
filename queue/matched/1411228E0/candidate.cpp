struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BFC48[];   // 0x00000001417BFC48
extern void* g_00000001417E7DE8[];   // 0x00000001417E7DE8

struct Value_141258FC0
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18

    void MergeFrom(const Value_141258FC0* pFrom);   // 0x0000000141258FC0
};

struct Bound_1411228E0
{
    Payload_1413832F0 tHead;                // 0x00
    char unk0x10[0x28 - 0x10];
    Value_141258FC0 tValue;                 // 0x28
    char unk0x48[0x58 - 0x48];
    unsigned long long nTail;               // 0x58
};
struct Callable_1411228E0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_1411228E0 tBound;                 // 0x10
};

__forceinline void CopyValue_1411228E0(Value_141258FC0* pTo, const Value_141258FC0* pFrom)
{
    pTo->pVtbl = g_00000001417E7DE8;
    pTo->p08 = nullptr;
    pTo->p10 = nullptr;
    pTo->p18 = nullptr;
    pTo->MergeFrom(pFrom);
}

__forceinline void CopyBound_1411228E0(Bound_1411228E0* pTo, const Bound_1411228E0* pFrom)
{
    new (&pTo->tHead) Payload_1413832F0(pFrom->tHead);
    CopyValue_1411228E0(&pTo->tValue, &pFrom->tValue);
    pTo->nTail = pFrom->nTail;
}

// Copies the callable into pWhere: the context, then the bound head, value and tail.
// 0x00000001411228E0
Callable_1411228E0* sub_00000001411228E0(const Callable_1411228E0* pThis, Callable_1411228E0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    CopyBound_1411228E0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001417BFC48;
    return pWhere;
}
