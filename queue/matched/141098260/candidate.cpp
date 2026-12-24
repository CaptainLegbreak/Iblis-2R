extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D2030[];   // 0x00000001416D2030

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Bound_141098260
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    unsigned long long aText[5];            // 0x28  string: data 0x28, length 0x30
    void* pExtra;                           // 0x50
};

struct Callable_141098260
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_141098260 tBound;                 // 0x10
};

__forceinline void CopyBound_141098260(Bound_141098260* pTo, const Bound_141098260* pFrom)
{
    unsigned long long* pValue = &pTo->nValue;
    *pValue = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pValue, (Storage_14006E5A0*)&pFrom->nValue);
    sub_000000014005CDB0((String_1400357E0*)pTo->aText, (const char*)((const void*)pFrom->aText[0]), pFrom->aText[1]);
    pTo->pExtra = pFrom->pExtra;
}

// Copies the callable into pWhere: the context, then the bound value, text and pointer.
// 0x0000000141098260
Callable_141098260* sub_0000000141098260(const Callable_141098260* pThis, Callable_141098260* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    CopyBound_141098260(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001416D2030;
    return pWhere;
}
