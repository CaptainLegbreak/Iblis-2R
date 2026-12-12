struct D2Object1409DB920Strc;
struct D2Context1409DB920Strc;

typedef void (*PFN1409DB920)(D2Object1409DB920Strc* pObject, void* pArg, D2Context1409DB920Strc* pContext);

struct D2Funcs1409DB920Strc
{
    void* pfn00;                        // 0x00
    void* pfn08;                        // 0x08
    void* pfn10;                        // 0x10
    PFN1409DB920 pfn;                        // 0x18
};

struct D2Context1409DB920Strc
{
    char pad0x00[0x10E0];
    D2Funcs1409DB920Strc* pFuncs;            // 0x10E0
};

struct D2Owner1409DB920Strc
{
    char pad0x00[0x3A8];
    D2Context1409DB920Strc* pContext;        // 0x3A8
};

struct D2Object1409DB920Strc
{
    D2Owner1409DB920Strc* pOwner;            // 0x00
};

// 0x00000001409DB920
void sub_00000001409DB920(D2Object1409DB920Strc* pObject, void* pArg)
{
    D2Context1409DB920Strc* pContext = pObject->pOwner->pContext;
    pContext->pFuncs->pfn(pObject, pArg, pContext);
}
