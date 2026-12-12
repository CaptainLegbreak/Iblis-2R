extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF2E0[];   // 0x00000001417BF2E0

void sub_00000001400781C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400781C0

struct Callable_14111C910
{
    void** pVtbl;               // 0x00
    unsigned long long nValue;  // 0x08
};

// 0x000000014111C910
Callable_14111C910* sub_000000014111C910(const Callable_14111C910* pThis, Callable_14111C910* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    unsigned long long* pValue = &pWhere->nValue;
    *pValue = 1;
    sub_00000001400781C0(pValue, &pThis->nValue);
    pWhere->pVtbl = g_00000001417BF2E0;
    return pWhere;
}
