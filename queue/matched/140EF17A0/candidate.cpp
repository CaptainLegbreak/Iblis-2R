struct D2Object140EF17A0Strc
{
    char pad0x00[0x60];
    void* pContext;                     // 0x60
    void (*pfnCallback)(void* pContext, void* pArg);   // 0x68
    void* pArg;                         // 0x70
};

// 0x0000000140EF17A0
bool sub_0000000140EF17A0(D2Object140EF17A0Strc* pObject)
{
    if (pObject->pContext || pObject->pfnCallback)
    {
        pObject->pfnCallback(pObject->pContext, pObject->pArg);
    }
    return true;
}
