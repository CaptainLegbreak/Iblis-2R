struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D2678[];   // 0x00000001416D2678
extern void* g_00000001416FA5E8[];   // 0x00000001416FA5E8

struct Value_1411D4620
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18

    void MergeFrom(const Value_1411D4620* pFrom);   // 0x00000001411D4620
};

struct Bound_14109E1B0
{
    Payload_1412F4B00 tHead;                // 0x00
    char unk0x10[0x28 - 0x10];
    Value_1411D4620 tValue;                 // 0x28
    char unk0x48[0x58 - 0x48];
    unsigned long long nTail;               // 0x58
};
struct Callable_14109E1B0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_14109E1B0 tBound;                 // 0x10
};

__forceinline void CopyValue_14109E1B0(Value_1411D4620* pTo, const Value_1411D4620* pFrom)
{
    pTo->pVtbl = g_00000001416FA5E8;
    pTo->p08 = nullptr;
    pTo->p10 = nullptr;
    pTo->p18 = nullptr;
    pTo->MergeFrom(pFrom);
}

__forceinline void CopyBound_14109E1B0(Bound_14109E1B0* pTo, const Bound_14109E1B0* pFrom)
{
    new (&pTo->tHead) Payload_1412F4B00(pFrom->tHead);
    CopyValue_14109E1B0(&pTo->tValue, &pFrom->tValue);
    pTo->nTail = pFrom->nTail;
}

// Copies the callable into pWhere: the context, then the bound head, value and tail.
// 0x000000014109E1B0
Callable_14109E1B0* sub_000000014109E1B0(const Callable_14109E1B0* pThis, Callable_14109E1B0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    CopyBound_14109E1B0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001416D2678;
    return pWhere;
}
