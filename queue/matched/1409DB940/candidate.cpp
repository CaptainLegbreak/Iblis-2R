struct sub_00000001409DB940Strc;

struct sub_00000001409DB940Funcs
{
    char pad0[0xA8];
    int (*pfnQuery)(sub_00000001409DB940Strc* p, void* pArg1, void* pArg2);
};

struct sub_00000001409DB940Strc
{
    char pad0[0x2D0];
    sub_00000001409DB940Funcs* pFuncs;
};

struct sub_00000001409DB940Out { int nValue; int nExtra; };

// 0x00000001409DB940
int sub_00000001409DB940(sub_00000001409DB940Strc* p, void* pArg1, void* pArg2, sub_00000001409DB940Out* pOut)
{
    sub_00000001409DB940Funcs* pFuncs = p->pFuncs;
    pOut->nValue = 0;
    pOut->nExtra = 0;
    if (pFuncs)
        pOut->nValue = pFuncs->pfnQuery(p, pArg1, pArg2);
    return 0;
}
