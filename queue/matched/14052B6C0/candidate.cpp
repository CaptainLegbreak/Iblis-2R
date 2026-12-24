struct sub_000000014052B6C0_Callback
{
    void* pReserved;
    void (*pfnInvoke)(int nValue, void* pArg);
};

// 0x000000014052B6C0
void sub_000000014052B6C0(sub_000000014052B6C0_Callback* pCallback, int* pValue, void** ppArg)
{
    pCallback->pfnInvoke(*pValue, *ppArg);
}
