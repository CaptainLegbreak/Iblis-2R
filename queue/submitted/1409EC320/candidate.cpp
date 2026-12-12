struct D2Object1409EC320Strc;

typedef int (*PFN1409EC320)(D2Object1409EC320Strc* pObject, void* pArg);

struct D2Funcs1409EC320Strc
{
    char pad0x00[0x60];
    PFN1409EC320 pfn60;                 // 0x60
};

struct D2Object1409EC320Strc
{
    char pad0x00[0x10];
    D2Funcs1409EC320Strc* pFuncs;       // 0x10
};

// 0x00000001409EC320
int sub_00000001409EC320(D2Object1409EC320Strc* pObject, void* pArg)
{
    PFN1409EC320 pfn = pObject->pFuncs->pfn60;
    if (pfn)
    {
        return pfn(pObject, pArg);
    }

    return 0x96;
}
