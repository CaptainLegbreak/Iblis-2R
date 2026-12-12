struct sub_0000000140C32150_Callback
{
    void* pReserved;
    void (*pfnInvoke)(void* pContext, void* pArg);
    void* pReserved2;
    void* pContext;
};

// 0x0000000140C32150
void sub_0000000140C32150(sub_0000000140C32150_Callback* pCallback, void** ppArg)
{
    pCallback->pfnInvoke(pCallback->pContext, *ppArg);
}
