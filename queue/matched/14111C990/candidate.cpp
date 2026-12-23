extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF5E0[];   // 0x00000001417BF5E0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Bound_14111C990
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    unsigned long long aText[5];            // 0x28  string: data 0x28, length 0x30
    void* pExtra;                           // 0x50
};

struct Callable_14111C990
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_14111C990 tBound;                 // 0x10
};

__forceinline void CopyBound_14111C990(Bound_14111C990* pTo, const Bound_14111C990* pFrom)
{
    unsigned long long* pValue = &pTo->nValue;
    *pValue = 1;
    sub_00000001400781C0((Storage_1400781C0*)pValue, (Storage_1400781C0*)&pFrom->nValue);
    sub_000000014005CDA0((String_140035890*)pTo->aText, (const char*)((const void*)pFrom->aText[0]), pFrom->aText[1]);
    pTo->pExtra = pFrom->pExtra;
}

// Copies the callable into pWhere: the context, then the bound value, text and pointer.
// 0x000000014111C990
Callable_14111C990* sub_000000014111C990(const Callable_14111C990* pThis, Callable_14111C990* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    CopyBound_14111C990(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001417BF5E0;
    return pWhere;
}
