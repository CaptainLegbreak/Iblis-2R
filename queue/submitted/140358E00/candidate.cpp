void sub_000000014034F7F0(void* pData, unsigned char nValue);   // 0x000000014034F7F0

// 0x0000000140358E00
void sub_0000000140358E00(char* pThis, unsigned char* pValue)
{
    sub_000000014034F7F0(pThis + 8, *pValue);
}
