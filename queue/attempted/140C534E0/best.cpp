struct sub_0000000140C534E0_Callback
{
    void* pReserved;
    void (*pfnInvoke)(void* pContext, void* pFirst, void* pArg);
    void* pReserved2;
    void* pContext;
};

// 0x0000000140C534E0
void sub_0000000140C534E0(sub_0000000140C534E0_Callback* pCallback, void* pUnused, void** ppArg)
{
    pCallback->pfnInvoke(pCallback->pContext, pUnused, *ppArg);
}
