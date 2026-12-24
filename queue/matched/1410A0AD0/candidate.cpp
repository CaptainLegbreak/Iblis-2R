extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416FB030[];   // 0x00000001416FB030
extern void* g_00000001416D2790[];   // 0x00000001416D2790

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Value_1410A0AD0
{
    void MergeFrom(const Value_1410A0AD0* pOther);   // 0x00000001411DC630

    void** pVtable;
    void* p08;
    void* p10;
    void* p18;
};

struct Bound_1410A0AD0
{
    Value_1410A0AD0 tValue;                      // 0x00
    unsigned long long nValue;              // 0x20
};

struct Callable_1410A0AD0
{
    void** pVtbl;                           // 0x00
    Bound_1410A0AD0 tBound;                      // 0x08
};

__forceinline void CopyBound_1410A0AD0(Bound_1410A0AD0* pTo, const Bound_1410A0AD0* pFrom)
{
    Value_1410A0AD0* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416FB030;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pCount, (Storage_14006E5A0*)&pFrom->nValue);
}

// Copies the callable into pWhere: the bound held value, the value.
// 0x00000001410A0AD0
Callable_1410A0AD0* sub_00000001410A0AD0(const Callable_1410A0AD0* pThis, Callable_1410A0AD0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    CopyBound_1410A0AD0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001416D2790;
    return pWhere;
}
