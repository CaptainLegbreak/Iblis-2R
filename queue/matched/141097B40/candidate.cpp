extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D1EB0[];   // 0x00000001416D1EB0

unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct sub_0000000141097B40_Callable
{
    void** pVtbl;               // 0x00
    void* pContext;             // 0x08
    unsigned long long nValue;  // 0x10
};

// 0x0000000141097B40
sub_0000000141097B40_Callable* sub_0000000141097B40(const sub_0000000141097B40_Callable* pThis, sub_0000000141097B40_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    unsigned long long* pValue = &pWhere->nValue;
    *pValue = 1;
    sub_000000014007FF80(pValue, &pThis->nValue);
    pWhere->pVtbl = g_00000001416D1EB0;
    return pWhere;
}
