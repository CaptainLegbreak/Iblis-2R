// The virtual move of a callable: base vtable, captured state, derived vtable.
struct Block_000000014030DF80_28
{
    void* aValues[2];
};

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141645E00[];   // 0x0000000141645E00

struct Callable_000000014030DF80
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    int nField_8;
    char aPad_C[4];
    void* pField_10;
    void* pField_18;
    void* pField_20;
    Block_000000014030DF80_28 tBlock_28;
    int nField_38;
    char bField_3C;
    char aPad_3D[3];
    void* pField_40;
};

// 0x000000014030DF80
Callable_000000014030DF80* sub_000000014030DF80(Callable_000000014030DF80* pThis, Callable_000000014030DF80* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->nField_8 = pThis->nField_8;
    pWhere->pField_10 = pThis->pField_10;
    pWhere->pField_18 = pThis->pField_18;
    pThis->pField_10 = 0;
    pThis->pField_18 = 0;
    pWhere->pField_20 = pThis->pField_20;
    pWhere->tBlock_28 = pThis->tBlock_28;
    pWhere->nField_38 = pThis->nField_38;
    pWhere->bField_3C = pThis->bField_3C;
    pWhere->pField_40 = pThis->pField_40;
    pWhere->pVtbl = g_0000000141645E00;
    return pWhere;
}
