extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF550[];   // 0x00000001417BF550

unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct Bound_14111BFC0
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    int nArg;                               // 0x28
};

struct Callable_14111BFC0
{
    void** pVtbl;                           // 0x00
    Bound_14111BFC0 tBound;                 // 0x08
};

__forceinline void CopyBound_14111BFC0(Bound_14111BFC0* pTo, const Bound_14111BFC0* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014008F8C0(pCount, &pFrom->nValue);
    pTo->nArg = pFrom->nArg;
}

// Copies the callable into pWhere: the bound value and int.
// 0x000000014111BFC0
Callable_14111BFC0* sub_000000014111BFC0(const Callable_14111BFC0* pThis, Callable_14111BFC0* pWhere)
{
    const Bound_14111BFC0* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_0000000141717548;
    CopyBound_14111BFC0(&pWhere->tBound, pFrom);
    pWhere->pVtbl = g_00000001417BF550;
    return pWhere;
}
