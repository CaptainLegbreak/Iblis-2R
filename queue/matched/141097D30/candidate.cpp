extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern const char g_00000001416F6440[];   // 0x00000001416F6440
extern void* g_00000001416D1F70[];   // 0x00000001416D1F70

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Value_141097D30
{
    void MergeFrom(const Value_141097D30* pOther);   // 0x00000001411BDC20

    void** pVtable;
    void* p08;
    void* p10;
    void* p18;
};

struct Bound_141097D30
{
    Value_141097D30 tValue;                      // 0x00
    unsigned long long nValue;              // 0x20
    char unk0x28[0x48 - 0x28];
    void* pExtra;                           // 0x48
};

struct Callable_141097D30
{
    void** pVtbl;                           // 0x00
    Bound_141097D30 tBound;                      // 0x08
};

__forceinline void CopyBound_141097D30(Bound_141097D30* pTo, const Bound_141097D30* pFrom)
{
    Value_141097D30* pValue = &pTo->tValue;
    pValue->pVtable = (void**)g_00000001416F6440;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pCount, (Storage_14006E5A0*)&pFrom->nValue);
    pTo->pExtra = pFrom->pExtra;
}

// Copies the callable into pWhere: the bound held value, the value and the pointer.
// 0x0000000141097D30
Callable_141097D30* sub_0000000141097D30(const Callable_141097D30* pThis, Callable_141097D30* pWhere)
{
    const Bound_141097D30* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_000000014162B7F8;
    CopyBound_141097D30(&pWhere->tBound, pFrom);
    pWhere->pVtbl = g_00000001416D1F70;
    return pWhere;
}
