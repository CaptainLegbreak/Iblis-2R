unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140E34820(unsigned char* pSettings, float fValue);   // 0x0000000140E34820

// 0x00000001400DCA00
void sub_00000001400DCA00(void* pContext, const int* pValue)
{
    const int nValue = *pValue;
    unsigned char* pSettings = sub_0000000140E21140();
    sub_0000000140E34820(pSettings, (float)nValue);
}
