extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D25D8[];   // 0x00000001416D25D8

unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct Callable_14109B540
{
    void** pVtbl;               // 0x00
    unsigned long long nValue;  // 0x08
};

// 0x000000014109B540
Callable_14109B540* sub_000000014109B540(const Callable_14109B540* pThis, Callable_14109B540* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    unsigned long long* pValue = &pWhere->nValue;
    *pValue = 1;
    sub_000000014007FF80(pValue, &pThis->nValue);
    pWhere->pVtbl = g_00000001416D25D8;
    return pWhere;
}
