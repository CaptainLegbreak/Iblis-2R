// 0x0000000140C6F400  the virtual move of a three-field callable: base vtable, fields copied with the owned one moved out, derived vtable

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417914D8[];   // 0x00000001417914D8

struct sub_0000000140C6F400_Callable
{
    void** pVtbl;
    void* pCapture1;
    void* pCapture2;
    void* pCapture3;
};

// 0x0000000140C6F400
sub_0000000140C6F400_Callable* sub_0000000140C6F400(sub_0000000140C6F400_Callable* pThis, sub_0000000140C6F400_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pCapture1 = pThis->pCapture1;
    pWhere->pCapture2 = pThis->pCapture2;

    pWhere->pCapture3 = pThis->pCapture3;
    pThis->pCapture3 = nullptr;
    pWhere->pVtbl = g_00000001417914D8;
    return pWhere;
}
