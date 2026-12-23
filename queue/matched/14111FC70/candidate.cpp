extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BFBE8[];   // 0x00000001417BFBE8

unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct Callable_14111FC70
{
    void** pVtbl;               // 0x00
    unsigned long long nValue;  // 0x08
};

// 0x000000014111FC70
Callable_14111FC70* sub_000000014111FC70(const Callable_14111FC70* pThis, Callable_14111FC70* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    unsigned long long* pValue = &pWhere->nValue;
    *pValue = 1;
    sub_000000014008F8C0(pValue, &pThis->nValue);
    pWhere->pVtbl = g_00000001417BFBE8;
    return pWhere;
}
