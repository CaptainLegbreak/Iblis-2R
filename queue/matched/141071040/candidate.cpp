#include <new>

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D04C0[];   // 0x00000001416D04C0

struct ValueSpan_14106F820;
struct ValueVector_14106F820
{
    ValueVector_14106F820(const ValueSpan_14106F820& tValues);   // 0x000000014106F820
};
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct sub_0000000141071040_Callable
{
    void** pVtbl;               // 0x00
    void* pContext;             // 0x08
    unsigned long long nValue;      // 0x10
    unsigned long long aState[4];   // 0x18
    unsigned long long aObject[3];  // 0x38
};

// 0x0000000141071040
sub_0000000141071040_Callable* sub_0000000141071040(const sub_0000000141071040_Callable* pThis, sub_0000000141071040_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    unsigned long long* pValue = &pWhere->nValue;
    *pValue = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pValue, (Storage_14006E5A0*)&pThis->nValue);
    new (pWhere->aObject) ValueVector_14106F820(*(const ValueSpan_14106F820*)pThis->aObject);
    pWhere->pVtbl = g_00000001416D04C0;
    return pWhere;
}
