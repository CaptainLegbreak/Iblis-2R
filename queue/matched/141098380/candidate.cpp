extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D1EE0[];   // 0x00000001416D1EE0

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct sub_0000000141098380_Callable
{
    void** pVtbl;               // 0x00
    void* pContext;             // 0x08
    unsigned long long nValue;  // 0x10
};

// 0x0000000141098380
sub_0000000141098380_Callable* sub_0000000141098380(const sub_0000000141098380_Callable* pThis, sub_0000000141098380_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    unsigned long long* pValue = &pWhere->nValue;
    *pValue = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pValue, (Storage_14006E5A0*)&pThis->nValue);
    pWhere->pVtbl = g_00000001416D1EE0;
    return pWhere;
}
