struct D2Object140979710Strc;

typedef int (*PFN140979710)(D2Object140979710Strc* pObject, void* pArg);

struct D2Funcs140979710Strc
{
    char pad0x00[0x60];
    PFN140979710 pfn60;                 // 0x60
};

struct D2Object140979710Strc
{
    char pad0x00[0x10];
    D2Funcs140979710Strc* pFuncs;       // 0x10
};

// 0x0000000140979710
int sub_0000000140979710(D2Object140979710Strc* pObject, void* pArg)
{
    PFN140979710 pfn = pObject->pFuncs->pfn60;
    if (pfn)
    {
        return pfn(pObject, pArg);
    }

    return 0x96;
}
