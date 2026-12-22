extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014179D468[];   // 0x000000014179D468
void String_000000014005D060(void* pTo, const void* pFrom);   // 0x000000014005D060

struct sub_0000000140D2CBE0_Callable
{
    void** volatile pVtbl;
    bool bFlag;                             // 0x08
    void* pValue;                           // 0x10
    alignas(8) char tObject[8];             // 0x18
};

// 0x0000000140D2CBE0
sub_0000000140D2CBE0_Callable* sub_0000000140D2CBE0(const sub_0000000140D2CBE0_Callable* pThis, sub_0000000140D2CBE0_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->bFlag = pThis->bFlag;
    pWhere->pValue = pThis->pValue;
    String_000000014005D060(&pWhere->tObject, &pThis->tObject);
    pWhere->pVtbl = g_000000014179D468;
    return pWhere;
}
