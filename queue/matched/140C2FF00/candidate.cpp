struct sub_0000000140C2FF00_Callback
{
    void* pReserved;
    void (*pfnInvoke)(void* pContext, void* pArg);
    void* pReserved2;
    void* pContext;
};

// 0x0000000140C2FF00
void sub_0000000140C2FF00(sub_0000000140C2FF00_Callback* pCallback, void* pUnused, void* pArg)
{
    pCallback->pfnInvoke(pCallback->pContext, pArg);
}
