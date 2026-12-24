struct sub_0000000141068AF0_Callback
{
    void* pReserved;
    void (*pfnInvoke)(void* pContext, void* pArg, void* pData);
    char aData[0x30];
    void* pContext;
};

// 0x0000000141068AF0
void sub_0000000141068AF0(sub_0000000141068AF0_Callback* pCallback, void* pArg)
{
    pCallback->pfnInvoke(pCallback->pContext, pArg, pCallback->aData);
}
