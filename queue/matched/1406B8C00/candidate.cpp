extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141745158[];   // 0x0000000141745158

void String_000000014005D060(void* pTo, const void* pFrom);   // 0x000000014005D060

struct Callable_1406B8C00
{
    void** pVtbl;       // 0x00
    void* pTarget;      // 0x08
    bool bFlag;         // 0x10
    unsigned long long aValue[1];   // 0x18
};

// 0x00000001406B8C00
Callable_1406B8C00* sub_00000001406B8C00(const Callable_1406B8C00* pThis, Callable_1406B8C00* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pTarget = pThis->pTarget;
    pWhere->bFlag = pThis->bFlag;
    String_000000014005D060(pWhere->aValue, pThis->aValue);
    pWhere->pVtbl = g_0000000141745158;
    return pWhere;
}
