struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417907F0[];   // 0x00000001417907F0

struct OptionalText_140C6BCF0
{
    unsigned long long aText[5];            // 0x00  string: data 0x00, length 0x08
    bool bHasValue;                         // 0x28
};

struct Callable_140C6BCF0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    short nValue;                           // 0x10
    char unk0x12[6];
    OptionalText_140C6BCF0 tOptional;       // 0x18
    unsigned long long aText[5];            // 0x48  string: data 0x48, length 0x50
    void* pExtra;                           // 0x70
};

__forceinline void CopyOptional_140C6BCF0(OptionalText_140C6BCF0* pTo, const OptionalText_140C6BCF0* pFrom)
{
    const bool bHasValue = pFrom->bHasValue;
    pTo->bHasValue = bHasValue;
    if (bHasValue)
        sub_000000014005CDA0((String_140035890*)pTo->aText, (const char*)((const void*)pFrom->aText[0]), pFrom->aText[1]);
}

// Copies the callable into pWhere: the context, a short value, the optional text, the text and a pointer.
// 0x0000000140C6BCF0
Callable_140C6BCF0* sub_0000000140C6BCF0(const Callable_140C6BCF0* pThis, Callable_140C6BCF0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    pWhere->nValue = pThis->nValue;
    CopyOptional_140C6BCF0(&pWhere->tOptional, &pThis->tOptional);
    sub_000000014005CDA0((String_140035890*)pWhere->aText, (const char*)((const void*)pThis->aText[0]), pThis->aText[1]);
    pWhere->pExtra = pThis->pExtra;
    pWhere->pVtbl = g_00000001417907F0;
    return pWhere;
}
