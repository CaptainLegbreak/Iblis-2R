struct sub_0000000140BB4FA0_Callback
{
    void* pReserved;
    void (*pfnInvoke)(void* pContext, void* pArg);
    void* pReserved2;
    void* pContext;
};

// 0x0000000140BB4FA0
void sub_0000000140BB4FA0(sub_0000000140BB4FA0_Callback* pCallback, void* pUnused, void* pArg)
{
    pCallback->pfnInvoke(pCallback->pContext, pArg);
}
