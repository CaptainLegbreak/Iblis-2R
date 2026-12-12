void sub_000000014058B480(void* pData, void* pArg, int nValue);   // 0x000000014058B480

// 0x00000001405C61F0
void sub_00000001405C61F0(char* pThis, void* pArg, int* pValue)
{
    sub_000000014058B480(pThis + 8, pArg, *pValue);
}
