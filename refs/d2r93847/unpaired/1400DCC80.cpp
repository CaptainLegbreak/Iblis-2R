// Applies the int the second argument points to through 0x140E34910 on the settings buffer (0x140E21140, tail call).

unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140E34910(unsigned char* pSettings, int nValue);   // 0x0000000140E34910

// 0x00000001400DCC80
void sub_00000001400DCC80(void* pContext, const int* pValue)
{
    const int nValue = *pValue;
    unsigned char* pSettings = sub_0000000140E21140();
    sub_0000000140E34910(pSettings, nValue);
}
