struct sub_0000000140489800_Callable
{
    const void* pVtbl;
    void* p08;
    void* p10;
};

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern const void* const g_00000001416499B8[];   // 0x00000001416499B8

// 0x0000000140489800
sub_0000000140489800_Callable* sub_0000000140489800(sub_0000000140489800_Callable* pThis, sub_0000000140489800_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->p08 = pThis->p08;
    pWhere->p10 = pThis->p10;
    pThis->p08 = nullptr;
    pThis->p10 = nullptr;
    pWhere->pVtbl = g_00000001416499B8;
    return pWhere;
}
