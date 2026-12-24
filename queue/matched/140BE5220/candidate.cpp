struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A31F0[];   // 0x00000001416A31F0

struct Bound_140BE5220
{
    unsigned long long aFirst[5];           // 0x00  string: data 0x00, length 0x08
    int nValue;                             // 0x28
    char unk0x2C[0x30 - 0x2C];
    unsigned long long aSecond[5];          // 0x30  string: data 0x30, length 0x38
    char unk0x58[0x60 - 0x58];
    void* pTail;                            // 0x60
};
struct Callable_140BE5220
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_140BE5220 tBound;                 // 0x10
};

__forceinline void CopyBound_140BE5220(Bound_140BE5220* pTo, const Bound_140BE5220* pFrom)
{
    sub_000000014005CDB0((String_1400357E0*)pTo->aFirst, (const char*)((const void*)pFrom->aFirst[0]), pFrom->aFirst[1]);
    pTo->nValue = pFrom->nValue;
    sub_000000014005CDB0((String_1400357E0*)pTo->aSecond, (const char*)((const void*)pFrom->aSecond[0]), pFrom->aSecond[1]);
    pTo->pTail = pFrom->pTail;
}

// Copies the callable into pWhere: the context, then the bound strings, value and tail pointer.
// 0x0000000140BE5220
Callable_140BE5220* sub_0000000140BE5220(const Callable_140BE5220* pThis, Callable_140BE5220* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    CopyBound_140BE5220(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001416A31F0;
    return pWhere;
}
