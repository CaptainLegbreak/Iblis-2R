extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417E06F0[];   // 0x00000001417E06F0
extern void* g_00000001417BD710[];   // 0x00000001417BD710

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Value_1410F5250
{
    void MergeFrom(const Value_1410F5250* pOther);   // 0x0000000141221180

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

struct Bound_1410F5250
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    Value_1410F5250 tValue;                 // 0x28
    char unk0x90[0x98 - 0x90];
    void* pExtra;                           // 0x98
};

struct Callable_1410F5250
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_1410F5250 tBound;                 // 0x10
};

__forceinline void CopyBound_1410F5250(Bound_1410F5250* pTo, const Bound_1410F5250* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_00000001400781C0((Storage_1400781C0*)pCount, (Storage_1400781C0*)&pFrom->nValue);
    Value_1410F5250* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417E06F0;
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
// 0x00000001410F5250
Callable_1410F5250* sub_00000001410F5250(const Callable_1410F5250* pThis, Callable_1410F5250* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    CopyBound_1410F5250(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001417BD710;
    return pWhere;
}
