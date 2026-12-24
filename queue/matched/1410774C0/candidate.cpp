struct sub_000000014112ECB0_Msg;
sub_000000014112ECB0_Msg* sub_000000014112ECB0(sub_000000014112ECB0_Msg* m, const sub_000000014112ECB0_Msg* pFrom);   // 0x000000014112ECB0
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
extern void* g_00000001416D0960[];   // 0x00000001416D0960

struct Bound_1410774C0
{
    Payload_1412F4B00 tHead;                // 0x00
    char unk0x10[0x28 - 0x10];
    char tBody[0x48];                       // 0x28
    unsigned long long nTail;               // 0x70
};
struct Callable_1410774C0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_1410774C0 tBound;                 // 0x10
};

__forceinline void CopyBound_1410774C0(Bound_1410774C0* pTo, const Bound_1410774C0* pFrom)
{
    new (&pTo->tHead) Payload_1412F4B00(pFrom->tHead);
    sub_000000014112ECB0((sub_000000014112ECB0_Msg*)pTo->tBody, (const sub_000000014112ECB0_Msg*)pFrom->tBody);
    pTo->nTail = pFrom->nTail;
}

// Copies the callable into pWhere: the context, then the bound head, body and tail.
// 0x00000001410774C0
Callable_1410774C0* sub_00000001410774C0(const Callable_1410774C0* pThis, Callable_1410774C0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    CopyBound_1410774C0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001416D0960;
    return pWhere;
}
