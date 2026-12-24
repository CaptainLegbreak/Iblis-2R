typedef void (*PFN141070FC0)(void* pContext, void* pArg, void* p38, void* p10);

struct D2Object141070FC0Strc
{
    void* p0;                           // 0x00
    PFN141070FC0 pfn;                   // 0x08
    char a10[0x38 - 0x10];              // 0x10
    char a38[0xA8 - 0x38];              // 0x38
    void* pContext;                     // 0xA8
};

// 0x0000000141070FC0
void sub_0000000141070FC0(D2Object141070FC0Strc* pObject, void* pArg)
{
    pObject->pfn(pObject->pContext, pArg, pObject->a38, pObject->a10);
}
