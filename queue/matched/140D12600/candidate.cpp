extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014179C298[];   // 0x000000014179C298

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Bound_140D12600
{
    unsigned long long aText[5];            // 0x00  string: data 0x00, length 0x08
    unsigned long long nValue;              // 0x28
    char unk0x30[0x50 - 0x30];
    void* pFirst;                           // 0x50
    void* pSecond;                          // 0x58
};

struct Callable_140D12600
{
    void** pVtbl;                           // 0x00
    Bound_140D12600 tBound;                 // 0x08
};

__forceinline void CopyBound_140D12600(Bound_140D12600* pTo, const Bound_140D12600* pFrom)
{
    sub_000000014005CDA0((String_140035890*)pTo->aText, (const char*)((const void*)pFrom->aText[0]), pFrom->aText[1]);
    unsigned long long* pValue = &pTo->nValue;
    *pValue = 1;
    sub_00000001400781C0((Storage_1400781C0*)pValue, (Storage_1400781C0*)&pFrom->nValue);
    pTo->pFirst = pFrom->pFirst;
    pTo->pSecond = pFrom->pSecond;
}

// Copies the callable into pWhere: the bound text, value and two pointers.
// 0x0000000140D12600
Callable_140D12600* sub_0000000140D12600(const Callable_140D12600* pThis, Callable_140D12600* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    CopyBound_140D12600(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_000000014179C298;
    return pWhere;
}
