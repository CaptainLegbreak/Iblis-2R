struct sub_00000001401121B0_Callback
{
    void* pReserved;
    void (*pfnInvoke)(int nFirst, int nSecond);
};

// 0x00000001401121B0
void sub_00000001401121B0(sub_00000001401121B0_Callback* pCallback, int* pFirst, int* pSecond)
{
    pCallback->pfnInvoke(*pFirst, *pSecond);
}
