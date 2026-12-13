struct sub_00000001410ECDD0_Callback
{
    void* pReserved;
    void (*pfnInvoke)(void* pContext, void* pArg, void* pData);
    char aData[0x30];
    void* pContext;
};

// 0x00000001410ECDD0
void sub_00000001410ECDD0(sub_00000001410ECDD0_Callback* pCallback, void* pArg)
{
    pCallback->pfnInvoke(pCallback->pContext, pArg, pCallback->aData);
}
