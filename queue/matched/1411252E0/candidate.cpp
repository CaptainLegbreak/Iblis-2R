extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417D5A60[];   // 0x00000001417D5A60
extern void* g_00000001417BFDA0[];   // 0x00000001417BFDA0

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Value_1411252E0
{
    void MergeFrom(const Value_1411252E0* pOther);   // 0x00000001411DA170

    const void* pVtable;                    // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
};

struct Callable_1411252E0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Value_1411252E0 tValue;                 // 0x10
    unsigned long long nValue;              // 0x48
};

// Copies the callable into pWhere: the context, the held value and the value.
// 0x00000001411252E0
Callable_1411252E0* sub_00000001411252E0(const Callable_1411252E0* pThis, Callable_1411252E0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    Value_1411252E0* pValue = &pWhere->tValue;
    pValue->pVtable = (const char*)g_00000001417D5A60;
    pValue->p08 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->n28 = 0;
    pValue->p10 = nullptr;
    pValue->n30 = 0;
    pValue->MergeFrom(&pThis->tValue);
    unsigned long long* pCount = &pWhere->nValue;
    *pCount = 1;
    sub_00000001400781C0((Storage_1400781C0*)pCount, (Storage_1400781C0*)&pThis->nValue);
    pWhere->pVtbl = g_00000001417BFDA0;
    return pWhere;
}
