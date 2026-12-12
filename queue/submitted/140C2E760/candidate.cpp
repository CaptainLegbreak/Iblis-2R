// 0x0000000140C2E760  the virtual move of a two-pointer callable: base vtable, captures moved out, derived vtable

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014178E2C0[];   // 0x000000014178E2C0

struct sub_0000000140C2E760_Callable
{
    void** pVtbl;
    void* pCapture1;
    void* pCapture2;
};

// 0x0000000140C2E760
sub_0000000140C2E760_Callable* sub_0000000140C2E760(sub_0000000140C2E760_Callable* pThis, sub_0000000140C2E760_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pCapture1 = pThis->pCapture1;
    pWhere->pCapture2 = pThis->pCapture2;
    pThis->pCapture1 = nullptr;
    pThis->pCapture2 = nullptr;
    pWhere->pVtbl = g_000000014178E2C0;
    return pWhere;
}
