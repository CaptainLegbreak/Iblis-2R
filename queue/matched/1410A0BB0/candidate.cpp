extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416E83D8[];   // 0x00000001416E83D8
extern void* g_00000001416D27F0[];   // 0x00000001416D27F0

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Value_1410A0BB0
{
    void MergeFrom(const Value_1410A0BB0* pOther);   // 0x0000000141155930

    const void* pVtable;                    // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
};

struct Callable_1410A0BB0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Value_1410A0BB0 tValue;                 // 0x10
    unsigned long long nValue;              // 0x48
};

// Copies the callable into pWhere: the context, the held value and the value.
// 0x00000001410A0BB0
Callable_1410A0BB0* sub_00000001410A0BB0(const Callable_1410A0BB0* pThis, Callable_1410A0BB0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    Value_1410A0BB0* pValue = &pWhere->tValue;
    pValue->pVtable = (const char*)g_00000001416E83D8;
    pValue->p08 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->n28 = 0;
    pValue->p10 = nullptr;
    pValue->n30 = 0;
    pValue->MergeFrom(&pThis->tValue);
    unsigned long long* pCount = &pWhere->nValue;
    *pCount = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pCount, (Storage_14006E5A0*)&pThis->nValue);
    pWhere->pVtbl = g_00000001416D27F0;
    return pWhere;
}
