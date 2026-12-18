unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140E37CC0(unsigned char* pSettings, bool bValue);   // 0x0000000140E37CC0

// 0x00000001400DC8E0
void sub_00000001400DC8E0(void* pContext, const int* pValue)
{
    const bool bValue = *pValue != 0;
    unsigned char* pSettings = sub_0000000140E21140();
    sub_0000000140E37CC0(pSettings, bValue);
}
