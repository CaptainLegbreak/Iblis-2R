unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140E34A40(unsigned char* pSettings, int nValue);   // 0x0000000140E34A40

// 0x00000001400DCC10
void sub_00000001400DCC10(void* pContext, const int* pValue)
{
    const int nValue = *pValue;
    unsigned char* pSettings = sub_0000000140E21140();
    sub_0000000140E34A40(pSettings, nValue + 2);
}
