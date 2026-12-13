typedef void (*PFN1410F5300)(void* pContext, void* pArg, void* p38, void* p10);

struct D2Object1410F5300Strc
{
    void* p0;                           // 0x00
    PFN1410F5300 pfn;                   // 0x08
    char a10[0x38 - 0x10];              // 0x10
    char a38[0xA8 - 0x38];              // 0x38
    void* pContext;                     // 0xA8
};

// 0x00000001410F5300
void sub_00000001410F5300(D2Object1410F5300Strc* pObject, void* pArg)
{
    pObject->pfn(pObject->pContext, pArg, pObject->a38, pObject->a10);
}
