struct sub_0000000140929600_Callback
{
    void* pReserved;
    void (*pfnInvoke)(void* pContext, void* pArg, int nValue);
    void* pReserved2;
    void* pContext;
};

// 0x0000000140929600
void sub_0000000140929600(sub_0000000140929600_Callback* pCallback, void* pArg, int* pValue)
{
    pCallback->pfnInvoke(pCallback->pContext, pArg, *pValue);
}
