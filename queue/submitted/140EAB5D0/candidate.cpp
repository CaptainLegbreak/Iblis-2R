void sub_0000000140EAB330(void* p1, const unsigned char* pData, int nType, unsigned char nValue);   // 0x0000000140EAB330

// 0x0000000140EAB5D0
int sub_0000000140EAB5D0(void* p1, const unsigned char* pData)
{
    sub_0000000140EAB330(p1, pData, 2, pData[1]);
    return 14;
}
