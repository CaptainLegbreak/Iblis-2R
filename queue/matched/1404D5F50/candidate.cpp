struct sub_00000001404D5F50_Callable
{
    const void* pVtbl;
    void* p08;
    void* p10;
};

extern void* g_0000000141717548[];   // 0x0000000141717548
extern const void* const g_0000000141736458[];   // 0x0000000141736458

// 0x00000001404D5F50
sub_00000001404D5F50_Callable* sub_00000001404D5F50(sub_00000001404D5F50_Callable* pThis, sub_00000001404D5F50_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->p08 = pThis->p08;
    pWhere->p10 = pThis->p10;
    pThis->p08 = nullptr;
    pThis->p10 = nullptr;
    pWhere->pVtbl = g_0000000141736458;
    return pWhere;
}
