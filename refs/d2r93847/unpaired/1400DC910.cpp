unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140E34490(unsigned char* pSettings, float fValue);   // 0x0000000140E34490

// 0x00000001400DC910
void sub_00000001400DC910(void* pUnused, int* pValue)
{
    int nValue = *pValue;
    unsigned char* pSettings = sub_0000000140E21140();
    sub_0000000140E34490(pSettings, (float)nValue / 1000.0f);
}
