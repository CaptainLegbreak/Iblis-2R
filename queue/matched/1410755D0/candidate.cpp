extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern void* g_00000001416D0758[];   // 0x00000001416D0758

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Value_141070BA0
{
    void MergeFrom(const Value_141070BA0* pOther);   // 0x00000001410F1350

    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
};

struct Callable_1410755D0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Value_141070BA0 tValue;                 // 0x10
    unsigned long long nValue;              // 0x30
};

// Copies the callable into pWhere: the context, the tracked value and the value.
// 0x00000001410755D0
Callable_1410755D0* sub_00000001410755D0(const Callable_1410755D0* pThis, Callable_1410755D0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    Value_141070BA0* pValue = &pWhere->tValue;
    pValue->pVtable = g_00000001416DE3E8;
    pValue->pData = nullptr;
    pValue->nSize = 0;
    pValue->nCapacity = 0;
    pValue->nFlags = 0;
    pValue->MergeFrom(&pThis->tValue);
    unsigned long long* pCount = &pWhere->nValue;
    *pCount = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pCount, (Storage_14006E5A0*)&pThis->nValue);
    pWhere->pVtbl = g_00000001416D0758;
    return pWhere;
}
