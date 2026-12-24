extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern void* g_00000001416D2490[];   // 0x00000001416D2490

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Value_141070BA0
{
    void MergeFrom(const Value_141070BA0* pOther);   // 0x00000001410F1350

    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
};

struct Bound_1410979D0
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    Value_141070BA0 tValue;                 // 0x28
    void* pExtra;                           // 0x48
};

struct Callable_1410979D0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_1410979D0 tBound;                 // 0x10
};

__forceinline void CopyBound_1410979D0(Bound_1410979D0* pTo, const Bound_1410979D0* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pCount, (Storage_14006E5A0*)&pFrom->nValue);
    Value_141070BA0* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416DE3E8;
    pValue->pData = nullptr;
    pValue->nSize = 0;
    pValue->nCapacity = 0;
    pValue->nFlags = 0;
    pValue->MergeFrom(&pFrom->tValue);
    pTo->pExtra = pFrom->pExtra;
}

// Copies the callable into pWhere: the context, then the bound value, tracked value and pointer.
// 0x00000001410979D0
Callable_1410979D0* sub_00000001410979D0(const Callable_1410979D0* pThis, Callable_1410979D0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    CopyBound_1410979D0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001416D2490;
    return pWhere;
}
