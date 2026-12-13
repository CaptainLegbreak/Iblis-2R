extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141800D78[];   // 0x0000000141800D78

void sub_00000001400781C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400781C0

struct Callable_141386760
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    unsigned long long nValue;              // 0x10
};

// Copies the callable into pWhere: the context and the value.
// 0x0000000141386760
Callable_141386760* sub_0000000141386760(const Callable_141386760* pThis, Callable_141386760* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    unsigned long long* pCount = &pWhere->nValue;
    *pCount = 1;
    sub_00000001400781C0(pCount, &pThis->nValue);
    pWhere->pVtbl = g_0000000141800D78;
    return pWhere;
}
