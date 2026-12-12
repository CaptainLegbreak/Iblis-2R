struct D2Object1409DB900Strc;
struct D2Context1409DB900Strc;

typedef void (*PFN1409DB900)(D2Object1409DB900Strc* pObject, void* pArg, D2Context1409DB900Strc* pContext);

struct D2Funcs1409DB900Strc
{
    void* pfn00;                        // 0x00
    void* pfn08;                        // 0x08
    PFN1409DB900 pfn;                        // 0x10
};

struct D2Context1409DB900Strc
{
    char pad0x00[0x10E0];
    D2Funcs1409DB900Strc* pFuncs;            // 0x10E0
};

struct D2Owner1409DB900Strc
{
    char pad0x00[0x3A8];
    D2Context1409DB900Strc* pContext;        // 0x3A8
};

struct D2Object1409DB900Strc
{
    D2Owner1409DB900Strc* pOwner;            // 0x00
};

// 0x00000001409DB900
void sub_00000001409DB900(D2Object1409DB900Strc* pObject, void* pArg)
{
    D2Context1409DB900Strc* pContext = pObject->pOwner->pContext;
    pContext->pFuncs->pfn(pObject, pArg, pContext);
}
