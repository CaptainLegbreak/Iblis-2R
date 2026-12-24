struct sub_0000000140E74790_Callback
{
    char pad[0x60];
    void* pContext;
    void (*pfnCall)(void* pContext, void* pArgs);
    char aArgs[8];
};

// 0x0000000140E74790
bool sub_0000000140E74790(sub_0000000140E74790_Callback* pCallback)
{
    if (pCallback->pContext || pCallback->pfnCall)
        pCallback->pfnCall(pCallback->pContext, pCallback->aArgs);
    return true;
}
