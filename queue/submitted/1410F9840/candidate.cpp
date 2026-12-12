struct sub_00000001410F9840_Callback
{
    void* pReserved;
    void (*pfnInvoke)(void* pContext, void* pFirst, void* pSecond, void* pData);
    char aData[0x28];
    void* pContext;
};

// 0x00000001410F9840
void sub_00000001410F9840(sub_00000001410F9840_Callback* pCallback, void* pFirst, void* pSecond)
{
    pCallback->pfnInvoke(pCallback->pContext, pFirst, pSecond, pCallback->aData);
}
