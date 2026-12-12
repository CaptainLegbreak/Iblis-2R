typedef void (*PFN141102900)(void* pContext, void* p38, void* p10);

struct D2Object141102900Strc
{
    void* p0;                           // 0x00
    PFN141102900 pfn;                   // 0x08
    char a10[0x38 - 0x10];              // 0x10
    char a38[0xE0 - 0x38];              // 0x38
    void* pContext;                     // 0xE0
};

// 0x0000000141102900
void sub_0000000141102900(D2Object141102900Strc* pObject)
{
    pObject->pfn(pObject->pContext, pObject->a38, pObject->a10);
}
