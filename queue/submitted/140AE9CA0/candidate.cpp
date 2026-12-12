int sub_0000000140AEB330(char* p1, const int* p2);   // 0x0000000140AEB330

// 0x0000000140AE9CA0
int sub_0000000140AE9CA0(char* pThis, const int* pValue)
{
    if (*pValue <= 0)
        return sub_0000000140AEB330(pThis + 0x50, pValue);
    return 0;
}
