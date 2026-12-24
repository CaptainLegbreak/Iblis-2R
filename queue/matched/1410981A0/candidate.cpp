extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D1E20[];   // 0x00000001416D1E20

unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct Callable_1410981A0
{
    void** pVtbl;               // 0x00
    unsigned long long nValue;  // 0x08
};

// 0x00000001410981A0
Callable_1410981A0* sub_00000001410981A0(const Callable_1410981A0* pThis, Callable_1410981A0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    unsigned long long* pValue = &pWhere->nValue;
    *pValue = 1;
    sub_000000014007FF80(pValue, &pThis->nValue);
    pWhere->pVtbl = g_00000001416D1E20;
    return pWhere;
}
