struct sub_0000000140C10E40_Callback
{
    void* pReserved;
    void (*pfnInvoke)(void* pContext, int nValue);
    void* pReserved2;
    void* pContext;
};

// 0x0000000140C10E40
void sub_0000000140C10E40(sub_0000000140C10E40_Callback* pCallback, int* pValue)
{
    pCallback->pfnInvoke(pCallback->pContext, *pValue);
}
