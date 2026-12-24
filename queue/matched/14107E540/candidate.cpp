typedef void (*PFN14107E540)(void* pContext, void* p38, void* p10);

struct D2Object14107E540Strc
{
    void* p0;                           // 0x00
    PFN14107E540 pfn;                   // 0x08
    char a10[0x38 - 0x10];              // 0x10
    char a38[0xE0 - 0x38];              // 0x38
    void* pContext;                     // 0xE0
};

// 0x000000014107E540
void sub_000000014107E540(D2Object14107E540Strc* pObject)
{
    pObject->pfn(pObject->pContext, pObject->a38, pObject->a10);
}
