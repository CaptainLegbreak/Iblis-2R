// The virtual move of a callable: base vtable, captured state, derived vtable.
struct Block_0000000140359220_28
{
    void* aValues[2];
};

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141732530[];   // 0x0000000141732530

struct Callable_0000000140359220
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    int nField_8;
    char aPad_C[4];
    void* pField_10;
    void* pField_18;
    void* pField_20;
    Block_0000000140359220_28 tBlock_28;
    int nField_38;
    char bField_3C;
    char aPad_3D[3];
    void* pField_40;
};

// 0x0000000140359220
Callable_0000000140359220* sub_0000000140359220(Callable_0000000140359220* pThis, Callable_0000000140359220* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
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
    pWhere->pVtbl = g_0000000141732530;
    return pWhere;
}
