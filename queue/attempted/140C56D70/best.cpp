// The virtual copy of a callable: base vtable, captured buffer and value, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014178FFB8[];   // 0x000000014178FFB8
void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
void* sub_000000014006B8F0(void* pTo, const void* pFrom);   // 0x000000014006B8F0

struct Callable
{
    void** pVtbl;
    const void* pData;
    unsigned long long nSize;
    char aRest[0x18];
    char aValue[8];
};

// 0x0000000140C56D70
Callable* sub_0000000140C56D70(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    sub_000000014005CDA0(&pWhere->pData, pThis->pData, pThis->nSize);
    sub_000000014006B8F0(pWhere->aValue, pThis->aValue);
    pWhere->pVtbl = g_000000014178FFB8;
    return pWhere;
}
