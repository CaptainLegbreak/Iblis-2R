void sub_00000001405D3910(void* pData, void* pArg, int nValue);   // 0x00000001405D3910

// 0x00000001405D3E70
void sub_00000001405D3E70(char* pThis, void* pArg, int* pValue)
{
    sub_00000001405D3910(pThis + 8, pArg, *pValue);
}
