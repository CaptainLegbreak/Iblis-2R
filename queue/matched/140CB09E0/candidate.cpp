typedef void (*PFN140CB09E0)(void* pContext, void* pArg, void* p10);

struct D2Object140CB09E0Strc
{
    void* p0;                           // 0x00
    PFN140CB09E0 pfn;                   // 0x08
    char a10[0xB0 - 0x10];              // 0x10
    void* pContext;                     // 0xB0
};

// 0x0000000140CB09E0
void sub_0000000140CB09E0(D2Object140CB09E0Strc* pObject, void** ppArg)
{
    pObject->pfn(pObject->pContext, *ppArg, pObject->a10);
}
