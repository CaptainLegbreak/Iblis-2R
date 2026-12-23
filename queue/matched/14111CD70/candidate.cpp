extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417E4238[];   // 0x00000001417E4238
extern void* g_00000001417BF370[];   // 0x00000001417BF370

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Value_14111CD70
{
    void MergeFrom(const Value_14111CD70* pOther);   // 0x000000014123E6D0

    const void* pVtable;                    // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    void* p30;                              // 0x30
};

struct Callable_14111CD70
{
    void** pVtbl;                           // 0x00
    int nId;                                // 0x08
    char unk0x0C[0x10 - 0x0C];
    unsigned long long aText[5];            // 0x10  string: data 0x10, length 0x18
    void* pContext;                         // 0x38
    unsigned long long nValue;              // 0x40
    char unk0x48[0x68 - 0x48];
    Value_14111CD70 tValue;                       // 0x68
};

// Copies the callable into pWhere: the id, the text, the context, the value and the held value.
// 0x000000014111CD70
Callable_14111CD70* sub_000000014111CD70(const Callable_14111CD70* pThis, Callable_14111CD70* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->nId = pThis->nId;
    sub_000000014005CDA0((String_140035890*)pWhere->aText, (const char*)((const void*)pThis->aText[0]), pThis->aText[1]);
    pWhere->pContext = pThis->pContext;
    unsigned long long* pCount = &pWhere->nValue;
    *pCount = 1;
    sub_00000001400781C0((Storage_1400781C0*)pCount, (Storage_1400781C0*)&pThis->nValue);
    Value_14111CD70* pValue = &pWhere->tValue;
    pValue->pVtable = (const char*)g_00000001417E4238;
    pValue->p08 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->n28 = 0;
    pValue->p10 = nullptr;
    pValue->p30 = nullptr;
    pValue->MergeFrom(&pThis->tValue);
    pWhere->pVtbl = g_00000001417BF370;
    return pWhere;
}
