extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141658580[];   // 0x0000000141658580

void String_000000014005D040(void* pTo, const void* pFrom);   // 0x000000014005D040

struct Callable_140649450
{
    void** pVtbl;       // 0x00
    void* pTarget;      // 0x08
    bool bFlag;         // 0x10
    unsigned long long aValue[1];   // 0x18
};

// 0x0000000140649450
Callable_140649450* sub_0000000140649450(const Callable_140649450* pThis, Callable_140649450* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pTarget = pThis->pTarget;
    pWhere->bFlag = pThis->bFlag;
    String_000000014005D040(pWhere->aValue, pThis->aValue);
    pWhere->pVtbl = g_0000000141658580;
    return pWhere;
}
