// 0x0000000140BB3810  the virtual move of a two-pointer callable: base vtable, captures moved out, derived vtable

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A0DC8[];   // 0x00000001416A0DC8

struct sub_0000000140BB3810_Callable
{
    void** pVtbl;
    void* pCapture1;
    void* pCapture2;
};

// 0x0000000140BB3810
sub_0000000140BB3810_Callable* sub_0000000140BB3810(sub_0000000140BB3810_Callable* pThis, sub_0000000140BB3810_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pCapture1 = pThis->pCapture1;
    pWhere->pCapture2 = pThis->pCapture2;
    pThis->pCapture1 = nullptr;
    pThis->pCapture2 = nullptr;
    pWhere->pVtbl = g_00000001416A0DC8;
    return pWhere;
}
