struct D2Object140E6D470Strc
{
    char pad0x00[0x60];
    void* pContext;                     // 0x60
    void (*pfnCallback)(void* pContext, void* pArg);   // 0x68
    void* pArg;                         // 0x70
};

// 0x0000000140E6D470
bool sub_0000000140E6D470(D2Object140E6D470Strc* pObject)
{
    if (pObject->pContext || pObject->pfnCallback)
    {
        pObject->pfnCallback(pObject->pContext, pObject->pArg);
    }
    return true;
}
