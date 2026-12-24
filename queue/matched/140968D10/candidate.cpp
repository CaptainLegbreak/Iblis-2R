struct D2Object140968D10Strc;
struct D2Context140968D10Strc;

typedef void (*PFN140968D10)(D2Object140968D10Strc* pObject, void* pArg, D2Context140968D10Strc* pContext);

struct D2Funcs140968D10Strc
{
    void* pfn00;                        // 0x00
    void* pfn08;                        // 0x08
    void* pfn10;                        // 0x10
    PFN140968D10 pfn;                        // 0x18
};

struct D2Context140968D10Strc
{
    char pad0x00[0x10E0];
    D2Funcs140968D10Strc* pFuncs;            // 0x10E0
};

struct D2Owner140968D10Strc
{
    char pad0x00[0x3A8];
    D2Context140968D10Strc* pContext;        // 0x3A8
};

struct D2Object140968D10Strc
{
    D2Owner140968D10Strc* pOwner;            // 0x00
};

// 0x0000000140968D10
void sub_0000000140968D10(D2Object140968D10Strc* pObject, void* pArg)
{
    D2Context140968D10Strc* pContext = pObject->pOwner->pContext;
    pContext->pFuncs->pfn(pObject, pArg, pContext);
}
