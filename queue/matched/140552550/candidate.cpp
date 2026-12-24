void sub_00000001404F8D40(void* pData, void* pArg, int nValue);   // 0x00000001404F8D40

// 0x0000000140552550
void sub_0000000140552550(char* pThis, void* pArg, int* pValue)
{
    sub_00000001404F8D40(pThis + 8, pArg, *pValue);
}
