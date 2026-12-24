#include <new>

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D0420[];   // 0x00000001416D0420

struct ValueSpan_14106F820;
struct ValueVector_14106F820
{
    ValueVector_14106F820(const ValueSpan_14106F820& tValues);   // 0x000000014106F820
};
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct sub_0000000141070E20_Callable
{
    void** pVtbl;               // 0x00
    void* pContext;             // 0x08
    unsigned long long aObject[3];  // 0x10
    unsigned long long nValue;      // 0x28
};

// 0x0000000141070E20
sub_0000000141070E20_Callable* sub_0000000141070E20(const sub_0000000141070E20_Callable* pThis, sub_0000000141070E20_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    new (pWhere->aObject) ValueVector_14106F820(*(const ValueSpan_14106F820*)pThis->aObject);
    unsigned long long* pValue = &pWhere->nValue;
    *pValue = 1;
    sub_000000014007FF80(pValue, &pThis->nValue);
    pWhere->pVtbl = g_00000001416D0420;
    return pWhere;
}
