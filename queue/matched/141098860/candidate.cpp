extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416F66A0[];   // 0x00000001416F66A0
extern void* g_00000001416D1E80[];   // 0x00000001416D1E80

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Value_141098860
{
    void MergeFrom(const Value_141098860* pOther);   // 0x00000001411B9530

    const void* pVtable;                    // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    void* p30;                              // 0x30
};

struct Callable_141098860
{
    void** pVtbl;                           // 0x00
    int nId;                                // 0x08
    char unk0x0C[0x10 - 0x0C];
    unsigned long long aText[5];            // 0x10  string: data 0x10, length 0x18
    void* pContext;                         // 0x38
    unsigned long long nValue;              // 0x40
    char unk0x48[0x68 - 0x48];
    Value_141098860 tValue;                       // 0x68
};

// Copies the callable into pWhere: the id, the text, the context, the value and the held value.
// 0x0000000141098860
Callable_141098860* sub_0000000141098860(const Callable_141098860* pThis, Callable_141098860* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->nId = pThis->nId;
    sub_000000014005CDB0((String_1400357E0*)pWhere->aText, (const char*)((const void*)pThis->aText[0]), pThis->aText[1]);
    pWhere->pContext = pThis->pContext;
    unsigned long long* pCount = &pWhere->nValue;
    *pCount = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pCount, (Storage_14006E5A0*)&pThis->nValue);
    Value_141098860* pValue = &pWhere->tValue;
    pValue->pVtable = (const char*)g_00000001416F66A0;
    pValue->p08 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->n28 = 0;
    pValue->p10 = nullptr;
    pValue->p30 = nullptr;
    pValue->MergeFrom(&pThis->tValue);
    pWhere->pVtbl = g_00000001416D1E80;
    return pWhere;
}
