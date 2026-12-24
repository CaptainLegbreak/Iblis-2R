extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D1F40[];   // 0x00000001416D1F40

unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct Bound_1410978D0
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    int nArg;                               // 0x28
};

struct Callable_1410978D0
{
    void** pVtbl;                           // 0x00
    Bound_1410978D0 tBound;                 // 0x08
};

__forceinline void CopyBound_1410978D0(Bound_1410978D0* pTo, const Bound_1410978D0* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014007FF80(pCount, &pFrom->nValue);
    pTo->nArg = pFrom->nArg;
}

// Copies the callable into pWhere: the bound value and int.
// 0x00000001410978D0
Callable_1410978D0* sub_00000001410978D0(const Callable_1410978D0* pThis, Callable_1410978D0* pWhere)
{
    const Bound_1410978D0* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_000000014162B7F8;
    CopyBound_1410978D0(&pWhere->tBound, pFrom);
    pWhere->pVtbl = g_00000001416D1F40;
    return pWhere;
}
