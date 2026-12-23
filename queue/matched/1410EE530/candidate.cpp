extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417D2E00[];   // 0x00000001417D2E00
extern void* g_00000001417BD680[];   // 0x00000001417BD680

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Member_1410EE530
{
    void ValueVector_1410EE5F0(const Member_1410EE530* pOther);   // 0x00000001410EE5F0

    void* aData[3];
};

struct Value_1410EE530
{
    void MergeFrom(const Value_1410EE530* pOther);   // 0x00000001411C5AE0

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
};

struct Bound_1410EE530
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    Member_1410EE530 tMember;               // 0x28
    Value_1410EE530 tValue;                 // 0x40
    void* pExtra;                           // 0x68
};

struct Callable_1410EE530
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_1410EE530 tBound;                 // 0x10
};

__forceinline void CopyBound_1410EE530(Bound_1410EE530* pTo, const Bound_1410EE530* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_00000001400781C0((Storage_1400781C0*)pCount, (Storage_1400781C0*)&pFrom->nValue);
    pTo->tMember.ValueVector_1410EE5F0(&pFrom->tMember);
    Value_1410EE530* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417D2E00;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    pTo->pExtra = pFrom->pExtra;
}

// Copies the callable into pWhere: the context, then the bound value, member, held value and pointer.
// 0x00000001410EE530
Callable_1410EE530* sub_00000001410EE530(const Callable_1410EE530* pThis, Callable_1410EE530* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    CopyBound_1410EE530(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001417BD680;
    return pWhere;
}
