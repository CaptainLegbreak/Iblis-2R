extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF5E0[];   // 0x00000001417BF5E0

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
void sub_00000001400781C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400781C0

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
    sub_00000001400781C0(pValue, &pFrom->nValue);
    sub_000000014005CDA0(pTo->aText, (const void*)pFrom->aText[0], pFrom->aText[1]);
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
