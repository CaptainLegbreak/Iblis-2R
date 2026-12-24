struct sub_0000000140BDBAB0_Callback
{
    void* pReserved;
    void (*pfnInvoke)(void* pContext, void* pFirst, void* pSecond, int nValue);
    void* pReserved2;
    void* pContext;
};

// 0x0000000140BDBAB0
void sub_0000000140BDBAB0(sub_0000000140BDBAB0_Callback* pCallback, void* pFirst, void* pSecond, int* pValue)
{
    pCallback->pfnInvoke(pCallback->pContext, pFirst, pSecond, *pValue);
}
