struct sub_0000000140EF8AC0_Callback
{
    char pad[0x60];
    void* pContext;
    void (*pfnCall)(void* pContext, void* pArgs);
    char aArgs[8];
};

// 0x0000000140EF8AC0
bool sub_0000000140EF8AC0(sub_0000000140EF8AC0_Callback* pCallback)
{
    if (pCallback->pContext || pCallback->pfnCall)
        pCallback->pfnCall(pCallback->pContext, pCallback->aArgs);
    return true;
}
