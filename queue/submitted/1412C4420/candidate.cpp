struct sub_00000001412C4420_Callable
{
    const void* pVtbl;
    void* p08;
    void* p10;
};

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern const void* const g_000000014170C848[];   // 0x000000014170C848

// 0x00000001412C4420
sub_00000001412C4420_Callable* sub_00000001412C4420(sub_00000001412C4420_Callable* pThis, sub_00000001412C4420_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->p08 = pThis->p08;
    pWhere->p10 = pThis->p10;
    pThis->p08 = nullptr;
    pThis->p10 = nullptr;
    pWhere->pVtbl = g_000000014170C848;
    return pWhere;
}
