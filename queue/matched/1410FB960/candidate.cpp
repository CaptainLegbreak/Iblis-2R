struct sub_00000001411B3370_Msg;
sub_00000001411B3370_Msg* sub_00000001411B3370(sub_00000001411B3370_Msg* m, const sub_00000001411B3370_Msg* pFrom);   // 0x00000001411B3370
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
extern void* g_00000001417BDF70[];   // 0x00000001417BDF70

struct Bound_1410FB960
{
    Payload_1413832F0 tHead;                // 0x00
    char unk0x10[0x28 - 0x10];
    char tBody[0x48];                       // 0x28
    unsigned long long nTail;               // 0x70
};
struct Callable_1410FB960
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_1410FB960 tBound;                 // 0x10
};

__forceinline void CopyBound_1410FB960(Bound_1410FB960* pTo, const Bound_1410FB960* pFrom)
{
    new (&pTo->tHead) Payload_1413832F0(pFrom->tHead);
    sub_00000001411B3370((sub_00000001411B3370_Msg*)pTo->tBody, (const sub_00000001411B3370_Msg*)pFrom->tBody);
    pTo->nTail = pFrom->nTail;
}

// Copies the callable into pWhere: the context, then the bound head, body and tail.
// 0x00000001410FB960
Callable_1410FB960* sub_00000001410FB960(const Callable_1410FB960* pThis, Callable_1410FB960* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    CopyBound_1410FB960(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001417BDF70;
    return pWhere;
}
