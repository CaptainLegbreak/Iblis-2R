extern void* g_0000000141717548[];   // 0x0000000141717548
extern char g_00000001417E0658[];   // 0x00000001417E0658
extern void* g_00000001417BD6B0[];   // 0x00000001417BD6B0

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Value_1410EE3F0
{
    void MergeFrom(const Value_1410EE3F0* pOther);   // 0x000000014121F6C0

    const void* pVtable;                    // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    int n30;                                // 0x30
    int n34;                                // 0x34
    void* p38;                              // 0x38
    bool b40;                               // 0x40
};

struct Bound_1410EE3F0
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    Value_1410EE3F0 tValue;                 // 0x28
};

struct Callable_1410EE3F0
{
    void** pVtbl;                           // 0x00
    Bound_1410EE3F0 tBound;                 // 0x08
};

__forceinline void CopyBound_1410EE3F0(Bound_1410EE3F0* pTo, const Bound_1410EE3F0* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_00000001400781C0((Storage_1400781C0*)pCount, (Storage_1400781C0*)&pFrom->nValue);
    Value_1410EE3F0* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417E0658;
    pValue->p08 = nullptr;
    pValue->p20 = nullptr;
    pValue->p28 = nullptr;
    pValue->n30 = 0;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->b40 = false;
    pValue->p38 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
}

// Copies the callable into pWhere: the bound value and held value.
// 0x00000001410EE3F0
Callable_1410EE3F0* sub_00000001410EE3F0(const Callable_1410EE3F0* pThis, Callable_1410EE3F0* pWhere)
{
    const Bound_1410EE3F0* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_0000000141717548;
    CopyBound_1410EE3F0(&pWhere->tBound, pFrom);
    pWhere->pVtbl = g_00000001417BD6B0;
    return pWhere;
}
