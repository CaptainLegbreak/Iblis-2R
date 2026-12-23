#include <new>

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BD770[];   // 0x00000001417BD770

struct ValueSpan_1410F3B00;
struct ValueVector_1410F3B00
{
    ValueVector_1410F3B00(const ValueSpan_1410F3B00& tValues);   // 0x00000001410F3B00
};
struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct sub_00000001410F51C0_Callable
{
    void** pVtbl;               // 0x00
    void* pContext;             // 0x08
    unsigned long long aObject[3];  // 0x10
    unsigned long long nValue;      // 0x28
};

// 0x00000001410F51C0
sub_00000001410F51C0_Callable* sub_00000001410F51C0(const sub_00000001410F51C0_Callable* pThis, sub_00000001410F51C0_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    new (pWhere->aObject) ValueVector_1410F3B00(*(const ValueSpan_1410F3B00*)pThis->aObject);
    unsigned long long* pValue = &pWhere->nValue;
    *pValue = 1;
    sub_00000001400781C0((Storage_1400781C0*)pValue, (Storage_1400781C0*)&pThis->nValue);
    pWhere->pVtbl = g_00000001417BD770;
    return pWhere;
}
