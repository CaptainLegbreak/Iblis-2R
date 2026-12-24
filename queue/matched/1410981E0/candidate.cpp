extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D1E20[];   // 0x00000001416D1E20

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Callable_1410981E0
{
    void** pVtbl;               // 0x00
    unsigned long long nValue;  // 0x08
};

// 0x00000001410981E0
Callable_1410981E0* sub_00000001410981E0(const Callable_1410981E0* pThis, Callable_1410981E0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    unsigned long long* pValue = &pWhere->nValue;
    *pValue = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pValue, (Storage_14006E5A0*)&pThis->nValue);
    pWhere->pVtbl = g_00000001416D1E20;
    return pWhere;
}
