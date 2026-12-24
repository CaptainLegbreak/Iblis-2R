struct Message_141133000;
Message_141133000* sub_0000000141133000(Message_141133000* pThis, void* pArena);   // 0x0000000141133000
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
extern void* g_00000001416D0030[];   // 0x00000001416D0030

struct Bound_141068C90
{
    Payload_1412F4B00 tHead;                // 0x00
    char unk0x10[0x28 - 0x10];
    char tBody[0x60];                       // 0x28
    unsigned long long nTail;               // 0x88
};
struct Callable_141068C90
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_141068C90 tBound;                 // 0x10
};

__forceinline void CopyBound_141068C90(Bound_141068C90* pTo, const Bound_141068C90* pFrom)
{
    new (&pTo->tHead) Payload_1412F4B00(pFrom->tHead);
    sub_0000000141133000((Message_141133000*)pTo->tBody, (void*)pFrom->tBody);
    pTo->nTail = pFrom->nTail;
}

// Copies the callable into pWhere: the context, then the bound head, body and tail.
// 0x0000000141068C90
Callable_141068C90* sub_0000000141068C90(const Callable_141068C90* pThis, Callable_141068C90* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    CopyBound_141068C90(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001416D0030;
    return pWhere;
}
