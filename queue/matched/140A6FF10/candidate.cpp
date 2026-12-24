int sub_0000000140A715A0(char* p1, const int* p2);   // 0x0000000140A715A0

// 0x0000000140A6FF10
int sub_0000000140A6FF10(char* pThis, const int* pValue)
{
    if (*pValue <= 0)
        return sub_0000000140A715A0(pThis + 0x50, pValue);
    return 0;
}
