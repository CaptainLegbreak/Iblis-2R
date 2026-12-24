extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416AEDE0[];   // 0x00000001416AEDE0

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Bound_140C8FBA0
{
    unsigned long long aText[5];            // 0x00  string: data 0x00, length 0x08
    unsigned long long nValue;              // 0x28
    char unk0x30[0x50 - 0x30];
    void* pFirst;                           // 0x50
    void* pSecond;                          // 0x58
};

struct Callable_140C8FBA0
{
    void** pVtbl;                           // 0x00
    Bound_140C8FBA0 tBound;                 // 0x08
};

__forceinline void CopyBound_140C8FBA0(Bound_140C8FBA0* pTo, const Bound_140C8FBA0* pFrom)
{
    sub_000000014005CDB0((String_1400357E0*)pTo->aText, (const char*)((const void*)pFrom->aText[0]), pFrom->aText[1]);
    unsigned long long* pValue = &pTo->nValue;
    *pValue = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pValue, (Storage_14006E5A0*)&pFrom->nValue);
    pTo->pFirst = pFrom->pFirst;
    pTo->pSecond = pFrom->pSecond;
}

// Copies the callable into pWhere: the bound text, value and two pointers.
// 0x0000000140C8FBA0
Callable_140C8FBA0* sub_0000000140C8FBA0(const Callable_140C8FBA0* pThis, Callable_140C8FBA0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    CopyBound_140C8FBA0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001416AEDE0;
    return pWhere;
}
