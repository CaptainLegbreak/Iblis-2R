extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern const char g_00000001416FA7B0[];   // 0x00000001416FA7B0
extern void* g_00000001416D2648[];   // 0x00000001416D2648

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Value_14109DF80
{
    void MergeFrom(const Value_14109DF80* pOther);   // 0x00000001411D5B40

    const void* pVtable;                    // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
};

struct Bound_14109DF80
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    Value_14109DF80 tValue;                 // 0x28
    char unk0x50[0x60 - 0x50];
    void* pExtra;                           // 0x60
};

struct Callable_14109DF80
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_14109DF80 tBound;                 // 0x10
};

__forceinline void CopyBound_14109DF80(Bound_14109DF80* pTo, const Bound_14109DF80* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pCount, (Storage_14006E5A0*)&pFrom->nValue);
    Value_14109DF80* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416FA7B0;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    pTo->pExtra = pFrom->pExtra;
}

// Copies the callable into pWhere: the context, then the bound value, held value and pointer.
// 0x000000014109DF80
Callable_14109DF80* sub_000000014109DF80(const Callable_14109DF80* pThis, Callable_14109DF80* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    CopyBound_14109DF80(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001416D2648;
    return pWhere;
}
