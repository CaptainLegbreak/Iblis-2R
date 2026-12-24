extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D25D8[];   // 0x00000001416D25D8

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Callable_14109B580
{
    void** pVtbl;               // 0x00
    unsigned long long nValue;  // 0x08
};

// 0x000000014109B580
Callable_14109B580* sub_000000014109B580(const Callable_14109B580* pThis, Callable_14109B580* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    unsigned long long* pValue = &pWhere->nValue;
    *pValue = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pValue, (Storage_14006E5A0*)&pThis->nValue);
    pWhere->pVtbl = g_00000001416D25D8;
    return pWhere;
}
