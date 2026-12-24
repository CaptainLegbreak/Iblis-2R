struct sub_00000001400F2E00_Callback
{
    void* pReserved;
    void (*pfnInvoke)(int nFirst, int nSecond);
};

// 0x00000001400F2E00
void sub_00000001400F2E00(sub_00000001400F2E00_Callback* pCallback, int* pFirst, int* pSecond)
{
    pCallback->pfnInvoke(*pFirst, *pSecond);
}
