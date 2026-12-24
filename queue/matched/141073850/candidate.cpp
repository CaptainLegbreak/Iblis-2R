struct sub_0000000141073850_Callback
{
    void* pReserved;
    void (*pfnInvoke)(void* pContext, void* pFirst, void* pSecond, void* pData);
    char aData[0x38];
    void* pContext;
};

// 0x0000000141073850
void sub_0000000141073850(sub_0000000141073850_Callback* pCallback, void* pFirst, void* pSecond)
{
    pCallback->pfnInvoke(pCallback->pContext, pFirst, pSecond, pCallback->aData);
}
