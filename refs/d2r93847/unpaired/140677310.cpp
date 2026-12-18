unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140E13C30(unsigned char* pSettings);   // 0x0000000140E13C30
void sub_0000000140E344A0(unsigned char* pSettings, int nValue);   // 0x0000000140E344A0

// 0x0000000140677310
void sub_0000000140677310()
{
    sub_0000000140E13C30(sub_0000000140E21140());
    unsigned char* pSettings = sub_0000000140E21140();
    sub_0000000140E344A0(pSettings, 0);
}
