struct sub_0000000140751430_Callback
{
    char pad[0x38];
    void (*pfnInvoke)(void* pContext, int nValue);
    int nValue;
    void* pContext;
};

// 0x0000000140751430
void sub_0000000140751430(sub_0000000140751430_Callback* pCallback)
{
    pCallback->pfnInvoke(pCallback->pContext, pCallback->nValue);
}
