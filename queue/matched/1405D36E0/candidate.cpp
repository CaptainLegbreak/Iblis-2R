void sub_00000001405D3230(void* pData, void* pArg, int nValue);   // 0x00000001405D3230

// 0x00000001405D36E0
void sub_00000001405D36E0(char* pThis, void* pArg, int* pValue)
{
    sub_00000001405D3230(pThis + 8, pArg, *pValue);
}
