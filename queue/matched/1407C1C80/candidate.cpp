struct sub_00000001407C1C80_Callback
{
    char pad[0x38];
    void (*pfnInvoke)(void* pContext, int nValue);
    int nValue;
    void* pContext;
};

// 0x00000001407C1C80
void sub_00000001407C1C80(sub_00000001407C1C80_Callback* pCallback)
{
    pCallback->pfnInvoke(pCallback->pContext, pCallback->nValue);
}
