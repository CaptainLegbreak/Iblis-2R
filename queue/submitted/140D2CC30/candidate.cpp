// The virtual copy of a callable whose capture holds a flag, a value and a text copied through its own constructor.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014179D468[];   // 0x000000014179D468

struct Text_0000000140D2CC30
{
    const char* pData;
    unsigned long long nSize;
};

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0

struct Callable_0000000140D2CC30
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    bool bFlag;
    void* pValue;
    Text_0000000140D2CC30 tText;
};

// 0x0000000140D2CC30
Callable_0000000140D2CC30* sub_0000000140D2CC30(const Callable_0000000140D2CC30* pThis, Callable_0000000140D2CC30* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->bFlag = pThis->bFlag;
    pWhere->pValue = pThis->pValue;
    sub_000000014005CDA0(&pWhere->tText, pThis->tText.pData, pThis->tText.nSize);
    pWhere->pVtbl = g_000000014179D468;
    return pWhere;
}
