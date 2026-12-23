extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern void* g_00000001417BDDC8[];   // 0x00000001417BDDC8

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Value_1410F4EE0
{
    void MergeFrom(const Value_1410F4EE0* pOther);   // 0x0000000141175800

    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
};

struct Callable_1410F9970
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Value_1410F4EE0 tValue;                 // 0x10
    unsigned long long nValue;              // 0x30
};

// Copies the callable into pWhere: the context, the tracked value and the value.
// 0x00000001410F9970
Callable_1410F9970* sub_00000001410F9970(const Callable_1410F9970* pThis, Callable_1410F9970* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    Value_1410F4EE0* pValue = &pWhere->tValue;
    pValue->pVtable = g_00000001417CBD98;
    pValue->pData = nullptr;
    pValue->nSize = 0;
    pValue->nCapacity = 0;
    pValue->nFlags = 0;
    pValue->MergeFrom(&pThis->tValue);
    unsigned long long* pCount = &pWhere->nValue;
    *pCount = 1;
    sub_00000001400781C0((Storage_1400781C0*)pCount, (Storage_1400781C0*)&pThis->nValue);
    pWhere->pVtbl = g_00000001417BDDC8;
    return pWhere;
}
