typedef void (*PFN140D33840)(void* pContext, void* pArg, void* p10);

struct D2Object140D33840Strc
{
    void* p0;                           // 0x00
    PFN140D33840 pfn;                   // 0x08
    char a10[0xB0 - 0x10];              // 0x10
    void* pContext;                     // 0xB0
};

// 0x0000000140D33840
void sub_0000000140D33840(D2Object140D33840Strc* pObject, void** ppArg)
{
    pObject->pfn(pObject->pContext, *ppArg, pObject->a10);
}
