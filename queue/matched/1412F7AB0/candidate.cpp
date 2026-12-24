extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141713BD0[];   // 0x0000000141713BD0

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Callable_1412F7AB0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    unsigned long long nValue;              // 0x10
};

// Copies the callable into pWhere: the context and the value.
// 0x00000001412F7AB0
Callable_1412F7AB0* sub_00000001412F7AB0(const Callable_1412F7AB0* pThis, Callable_1412F7AB0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    unsigned long long* pCount = &pWhere->nValue;
    *pCount = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pCount, (Storage_14006E5A0*)&pThis->nValue);
    pWhere->pVtbl = g_0000000141713BD0;
    return pWhere;
}
