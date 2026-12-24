extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416E5810[];   // 0x00000001416E5810
extern void* g_00000001416D00D0[];   // 0x00000001416D00D0

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Member_14106A250
{
    void ValueVector_14106A310(const Member_14106A250* pOther);   // 0x000000014106A310

    void* aData[3];
};

struct Value_14106A250
{
    void MergeFrom(const Value_14106A250* pOther);   // 0x0000000141141380

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
};

struct Bound_14106A250
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    Member_14106A250 tMember;               // 0x28
    Value_14106A250 tValue;                 // 0x40
    void* pExtra;                           // 0x68
};

struct Callable_14106A250
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_14106A250 tBound;                 // 0x10
};

__forceinline void CopyBound_14106A250(Bound_14106A250* pTo, const Bound_14106A250* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pCount, (Storage_14006E5A0*)&pFrom->nValue);
    pTo->tMember.ValueVector_14106A310(&pFrom->tMember);
    Value_14106A250* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416E5810;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    pTo->pExtra = pFrom->pExtra;
}

// Copies the callable into pWhere: the context, then the bound value, member, held value and pointer.
// 0x000000014106A250
Callable_14106A250* sub_000000014106A250(const Callable_14106A250* pThis, Callable_14106A250* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    CopyBound_14106A250(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001416D00D0;
    return pWhere;
}
