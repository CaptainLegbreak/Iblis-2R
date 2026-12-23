struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141790790[];   // 0x0000000141790790

struct Bound_140C60630
{
    unsigned long long aFirst[5];           // 0x00  string: data 0x00, length 0x08
    int nValue;                             // 0x28
    char unk0x2C[0x30 - 0x2C];
    unsigned long long aSecond[5];          // 0x30  string: data 0x30, length 0x38
    char unk0x58[0x60 - 0x58];
    void* pTail;                            // 0x60
};
struct Callable_140C60630
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_140C60630 tBound;                 // 0x10
};

__forceinline void CopyBound_140C60630(Bound_140C60630* pTo, const Bound_140C60630* pFrom)
{
    sub_000000014005CDA0((String_140035890*)pTo->aFirst, (const char*)((const void*)pFrom->aFirst[0]), pFrom->aFirst[1]);
    pTo->nValue = pFrom->nValue;
    sub_000000014005CDA0((String_140035890*)pTo->aSecond, (const char*)((const void*)pFrom->aSecond[0]), pFrom->aSecond[1]);
    pTo->pTail = pFrom->pTail;
}

// Copies the callable into pWhere: the context, then the bound strings, value and tail pointer.
// 0x0000000140C60630
Callable_140C60630* sub_0000000140C60630(const Callable_140C60630* pThis, Callable_140C60630* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    CopyBound_140C60630(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_0000000141790790;
    return pWhere;
}
