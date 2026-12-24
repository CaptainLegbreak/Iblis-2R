struct D2Object140968CF0Strc;
struct D2Context140968CF0Strc;

typedef void (*PFN140968CF0)(D2Object140968CF0Strc* pObject, void* pArg, D2Context140968CF0Strc* pContext);

struct D2Funcs140968CF0Strc
{
    void* pfn00;                        // 0x00
    void* pfn08;                        // 0x08
    PFN140968CF0 pfn;                        // 0x10
};

struct D2Context140968CF0Strc
{
    char pad0x00[0x10E0];
    D2Funcs140968CF0Strc* pFuncs;            // 0x10E0
};

struct D2Owner140968CF0Strc
{
    char pad0x00[0x3A8];
    D2Context140968CF0Strc* pContext;        // 0x3A8
};

struct D2Object140968CF0Strc
{
    D2Owner140968CF0Strc* pOwner;            // 0x00
};

// 0x0000000140968CF0
void sub_0000000140968CF0(D2Object140968CF0Strc* pObject, void* pArg)
{
    D2Context140968CF0Strc* pContext = pObject->pOwner->pContext;
    pContext->pFuncs->pfn(pObject, pArg, pContext);
}
