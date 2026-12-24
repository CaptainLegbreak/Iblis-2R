struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A3A18[];   // 0x00000001416A3A18

struct OptionalText_140BF08A0
{
    unsigned long long aText[5];            // 0x00  string: data 0x00, length 0x08
    bool bHasValue;                         // 0x28
};

struct Callable_140BF08A0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    short nValue;                           // 0x10
    char unk0x12[6];
    OptionalText_140BF08A0 tOptional;       // 0x18
    unsigned long long aText[5];            // 0x48  string: data 0x48, length 0x50
    void* pExtra;                           // 0x70
};

__forceinline void CopyOptional_140BF08A0(OptionalText_140BF08A0* pTo, const OptionalText_140BF08A0* pFrom)
{
    const bool bHasValue = pFrom->bHasValue;
    pTo->bHasValue = bHasValue;
    if (bHasValue)
        sub_000000014005CDB0((String_1400357E0*)pTo->aText, (const char*)((const void*)pFrom->aText[0]), pFrom->aText[1]);
}

// Copies the callable into pWhere: the context, a short value, the optional text, the text and a pointer.
// 0x0000000140BF08A0
Callable_140BF08A0* sub_0000000140BF08A0(const Callable_140BF08A0* pThis, Callable_140BF08A0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    pWhere->nValue = pThis->nValue;
    CopyOptional_140BF08A0(&pWhere->tOptional, &pThis->tOptional);
    sub_000000014005CDB0((String_1400357E0*)pWhere->aText, (const char*)((const void*)pThis->aText[0]), pThis->aText[1]);
    pWhere->pExtra = pThis->pExtra;
    pWhere->pVtbl = g_00000001416A3A18;
    return pWhere;
}
