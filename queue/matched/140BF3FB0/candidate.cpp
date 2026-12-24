// 0x0000000140BF3FB0  the virtual move of a three-field callable: base vtable, fields copied with the owned one moved out, derived vtable

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A3F30[];   // 0x00000001416A3F30

struct sub_0000000140BF3FB0_Callable
{
    void** pVtbl;
    void* pCapture1;
    void* pCapture2;
    void* pCapture3;
};

// 0x0000000140BF3FB0
sub_0000000140BF3FB0_Callable* sub_0000000140BF3FB0(sub_0000000140BF3FB0_Callable* pThis, sub_0000000140BF3FB0_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pCapture1 = pThis->pCapture1;
    pWhere->pCapture2 = pThis->pCapture2;

    pWhere->pCapture3 = pThis->pCapture3;
    pThis->pCapture3 = nullptr;
    pWhere->pVtbl = g_00000001416A3F30;
    return pWhere;
}
