struct sub_0000000140BF0B40_Callback
{
    void* pReserved;
    char (*pfnInvoke)(void* pContext, void* pFirst, void* pSecond, void* pThird);
    void* pReserved2;
    void* pContext;
};

// 0x0000000140BF0B40
char sub_0000000140BF0B40(sub_0000000140BF0B40_Callback* pCallback, void* pFirst, void* pSecond, void** ppThird)
{
    return pCallback->pfnInvoke(pCallback->pContext, pFirst, pSecond, *ppThird);
}
