struct sub_00000001404D5F40_Callback
{
    void* pReserved;
    void (*pfnInvoke)(void* pContext, void* pArg);
    void* pReserved2;
    void* pContext;
};

// 0x00000001404D5F40
void sub_00000001404D5F40(sub_00000001404D5F40_Callback* pCallback, void** ppArg)
{
    pCallback->pfnInvoke(pCallback->pContext, *ppArg);
}
