struct sub_00000001404897F0_Callback
{
    void* pReserved;
    void (*pfnInvoke)(void* pContext, void* pArg);
    void* pReserved2;
    void* pContext;
};

// 0x00000001404897F0
void sub_00000001404897F0(sub_00000001404897F0_Callback* pCallback, void** ppArg)
{
    pCallback->pfnInvoke(pCallback->pContext, *ppArg);
}
