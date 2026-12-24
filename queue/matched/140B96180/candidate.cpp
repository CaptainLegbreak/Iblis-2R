struct sub_0000000140B96180_Callback
{
    void* pReserved;
    void (*pfnInvoke)(void* pContext, int nValue);
    void* pReserved2;
    void* pContext;
};

// 0x0000000140B96180
void sub_0000000140B96180(sub_0000000140B96180_Callback* pCallback, int* pValue)
{
    pCallback->pfnInvoke(pCallback->pContext, *pValue);
}
