extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416F6AC8[];   // 0x00000001416F6AC8
extern void* g_00000001416D1DC0[];   // 0x00000001416D1DC0

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Value_141098CA0
{
    void MergeFrom(const Value_141098CA0* pOther);   // 0x00000001411B8A00

    void** pVtable;
    void* pFirst;
    void* pSecond;
};

struct Callable_141098CA0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Value_141098CA0 tValue;                 // 0x10
    unsigned long long nValue;              // 0x28
};

// Copies the callable into pWhere: the context, the held value and the value.
// 0x0000000141098CA0
Callable_141098CA0* sub_0000000141098CA0(const Callable_141098CA0* pThis, Callable_141098CA0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    Value_141098CA0* pValue = &pWhere->tValue;
    pValue->pVtable = g_00000001416F6AC8;
    pValue->pFirst = nullptr;
    pValue->pSecond = nullptr;
    pValue->MergeFrom(&pThis->tValue);
    unsigned long long* pCount = &pWhere->nValue;
    *pCount = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pCount, (Storage_14006E5A0*)&pThis->nValue);
    pWhere->pVtbl = g_00000001416D1DC0;
    return pWhere;
}
