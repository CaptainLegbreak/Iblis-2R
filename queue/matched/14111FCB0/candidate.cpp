extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BFBE8[];   // 0x00000001417BFBE8

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Callable_14111FCB0
{
    void** pVtbl;               // 0x00
    unsigned long long nValue;  // 0x08
};

// 0x000000014111FCB0
Callable_14111FCB0* sub_000000014111FCB0(const Callable_14111FCB0* pThis, Callable_14111FCB0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    unsigned long long* pValue = &pWhere->nValue;
    *pValue = 1;
    sub_00000001400781C0((Storage_1400781C0*)pValue, (Storage_1400781C0*)&pThis->nValue);
    pWhere->pVtbl = g_00000001417BFBE8;
    return pWhere;
}
