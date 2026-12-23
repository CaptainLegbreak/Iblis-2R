extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF490[];   // 0x00000001417BF490

unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct sub_000000014111CA60_Callable
{
    void** pVtbl;               // 0x00
    void* pContext;             // 0x08
    unsigned long long nValue;  // 0x10
};

// 0x000000014111CA60
sub_000000014111CA60_Callable* sub_000000014111CA60(const sub_000000014111CA60_Callable* pThis, sub_000000014111CA60_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    unsigned long long* pValue = &pWhere->nValue;
    *pValue = 1;
    sub_000000014008F8C0(pValue, &pThis->nValue);
    pWhere->pVtbl = g_00000001417BF490;
    return pWhere;
}
