unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140E33860(unsigned char* pSettings, float fValue);   // 0x0000000140E33860

// 0x00000001400E0940
void sub_00000001400E0940(void* pUnused, int* pValue)
{
    int nValue = *pValue;
    unsigned char* pSettings = sub_0000000140E21140();
    sub_0000000140E33860(pSettings, (float)nValue / 100.0f);
}
