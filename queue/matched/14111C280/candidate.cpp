extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF460[];   // 0x00000001417BF460

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct sub_000000014111C280_Callable
{
    void** pVtbl;               // 0x00
    void* pContext;             // 0x08
    unsigned long long nValue;  // 0x10
};

// 0x000000014111C280
sub_000000014111C280_Callable* sub_000000014111C280(const sub_000000014111C280_Callable* pThis, sub_000000014111C280_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    unsigned long long* pValue = &pWhere->nValue;
    *pValue = 1;
    sub_00000001400781C0((Storage_1400781C0*)pValue, (Storage_1400781C0*)&pThis->nValue);
    pWhere->pVtbl = g_00000001417BF460;
    return pWhere;
}
