struct sub_00000001410F7BF0_Callback
{
    void* pReserved;
    void (*pfnInvoke)(void* pContext, void* pFirst, void* pSecond, void* pData);
    char aData[0x38];
    void* pContext;
};

// 0x00000001410F7BF0
void sub_00000001410F7BF0(sub_00000001410F7BF0_Callback* pCallback, void* pFirst, void* pSecond)
{
    pCallback->pfnInvoke(pCallback->pContext, pFirst, pSecond, pCallback->aData);
}
