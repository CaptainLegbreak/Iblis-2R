struct sub_0000000140968D30Strc;

struct sub_00000001409DB940Funcs
{
    char pad0[0xA8];
    int (*pfnQuery)(sub_0000000140968D30Strc* p, void* pArg1, void* pArg2);
};

struct sub_0000000140968D30Strc
{
    char pad0[0x2D0];
    sub_00000001409DB940Funcs* pFuncs;
};

struct sub_0000000140968D30Out { int nValue; int nExtra; };

// 0x0000000140968D30
int sub_0000000140968D30(sub_0000000140968D30Strc* p, void* pArg1, void* pArg2, sub_0000000140968D30Out* pOut)
{
    sub_00000001409DB940Funcs* pFuncs = p->pFuncs;
    pOut->nValue = 0;
    pOut->nExtra = 0;
    if (pFuncs)
        pOut->nValue = pFuncs->pfnQuery(p, pArg1, pArg2);
    return 0;
}
