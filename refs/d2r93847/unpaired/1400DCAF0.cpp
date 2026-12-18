unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140E34A50(unsigned char* pSettings, int nValue);   // 0x0000000140E34A50

// 0x00000001400DCAF0
void sub_00000001400DCAF0(void* pContext, const int* pValue)
{
    const int nValue = *pValue;
    unsigned char* pSettings = sub_0000000140E21140();
    sub_0000000140E34A50(pSettings, nValue + 1);
}
