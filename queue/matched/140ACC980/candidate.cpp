typedef void (*PFN140ACC980)(void* pContext, void* pArg);

struct D2Object140ACC980Strc
{
    void* p0;                           // 0x00
    void* pArg;                         // 0x08
    char pad0x10[0x20 - 0x10];
    PFN140ACC980 pfnCallback;           // 0x20
    void* pContext;                     // 0x28
};

// 0x0000000140ACC980
void sub_0000000140ACC980(D2Object140ACC980Strc* pObject)
{
    if (pObject->pfnCallback)
    {
        pObject->pfnCallback(pObject->pContext, pObject->pArg);
    }
}
