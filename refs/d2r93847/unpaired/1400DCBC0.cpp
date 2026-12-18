unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140E34940(unsigned char* pSettings, unsigned char nValue);   // 0x0000000140E34940

// 0x00000001400DCBC0
void sub_00000001400DCBC0(void* pContext, const int* pValue)
{
    const int nValue = *pValue;
    unsigned char* pSettings = sub_0000000140E21140();
    sub_0000000140E34940(pSettings, (unsigned char)nValue);
}
