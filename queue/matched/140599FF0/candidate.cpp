struct sub_0000000140599FF0_Callback
{
    void* pReserved;
    void (*pfnInvoke)(int nValue, void* pArg);
};

// 0x0000000140599FF0
void sub_0000000140599FF0(sub_0000000140599FF0_Callback* pCallback, int* pValue, void** ppArg)
{
    pCallback->pfnInvoke(*pValue, *ppArg);
}
