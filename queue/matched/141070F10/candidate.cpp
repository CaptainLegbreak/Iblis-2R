extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416F3038[];   // 0x00000001416F3038
extern void* g_00000001416D0330[];   // 0x00000001416D0330

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Value_141070F10
{
    void MergeFrom(const Value_141070F10* pOther);   // 0x000000014119C910

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    int n30;                                // 0x30
    int n34;                                // 0x34
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    void* p50;                              // 0x50
    int n58;                                // 0x58
    int n5C;                                // 0x5C
    void* p60;                              // 0x60
};

struct Bound_141070F10
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    Value_141070F10 tValue;                 // 0x28
    char unk0x90[0x98 - 0x90];
    void* pExtra;                           // 0x98
};

struct Callable_141070F10
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_141070F10 tBound;                 // 0x10
};

__forceinline void CopyBound_141070F10(Bound_141070F10* pTo, const Bound_141070F10* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pCount, (Storage_14006E5A0*)&pFrom->nValue);
    Value_141070F10* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416F3038;
    pValue->p08 = nullptr;
    pValue->p20 = nullptr;
    pValue->p28 = nullptr;
    pValue->n30 = 0;
    pValue->p38 = nullptr;
    pValue->p40 = nullptr;
    pValue->p48 = nullptr;
    pValue->p50 = nullptr;
    pValue->n58 = 0;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->p60 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    pTo->pExtra = pFrom->pExtra;
}

// Copies the callable into pWhere: the context, then the bound value, held value and pointer.
// 0x0000000141070F10
Callable_141070F10* sub_0000000141070F10(const Callable_141070F10* pThis, Callable_141070F10* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    CopyBound_141070F10(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001416D0330;
    return pWhere;
}
