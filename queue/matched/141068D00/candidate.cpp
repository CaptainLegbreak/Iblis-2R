typedef void (*PFN141068D00)(void* pContext, void* p38, void* p10);

struct D2Object141068D00Strc
{
    void* p0;                           // 0x00
    PFN141068D00 pfn;                   // 0x08
    char a10[0x38 - 0x10];              // 0x10
    char a38[0x98 - 0x38];              // 0x38
    void* pContext;                     // 0x98
};

// 0x0000000141068D00
void sub_0000000141068D00(D2Object141068D00Strc* pObject)
{
    pObject->pfn(pObject->pContext, pObject->a38, pObject->a10);
}
