struct sub_00000001408B8030_Callback
{
    void* pReserved;
    void (*pfnInvoke)(void* pContext, void* pArg, int nValue);
    void* pReserved2;
    void* pContext;
};

// 0x00000001408B8030
void sub_00000001408B8030(sub_00000001408B8030_Callback* pCallback, void* pArg, int* pValue)
{
    pCallback->pfnInvoke(pCallback->pContext, pArg, *pValue);
}
