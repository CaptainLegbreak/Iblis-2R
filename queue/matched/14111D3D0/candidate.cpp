extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417E3F40[];   // 0x00000001417E3F40
extern void* g_00000001417BF310[];   // 0x00000001417BF310

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Value_14111D3D0
{
    void MergeFrom(const Value_14111D3D0* pOther);   // 0x000000014123D270

    void** pVtable;
    void* pFirst;
    void* pSecond;
};

struct Callable_14111D3D0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Value_14111D3D0 tValue;                 // 0x10
    unsigned long long nValue;              // 0x28
};

// Copies the callable into pWhere: the context, the held value and the value.
// 0x000000014111D3D0
Callable_14111D3D0* sub_000000014111D3D0(const Callable_14111D3D0* pThis, Callable_14111D3D0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    Value_14111D3D0* pValue = &pWhere->tValue;
    pValue->pVtable = g_00000001417E3F40;
    pValue->pFirst = nullptr;
    pValue->pSecond = nullptr;
    pValue->MergeFrom(&pThis->tValue);
    unsigned long long* pCount = &pWhere->nValue;
    *pCount = 1;
    sub_00000001400781C0((Storage_1400781C0*)pCount, (Storage_1400781C0*)&pThis->nValue);
    pWhere->pVtbl = g_00000001417BF310;
    return pWhere;
}
