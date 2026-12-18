unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140E34850(unsigned char* pSettings, unsigned char nValue);   // 0x0000000140E34850

// 0x000000014079D900
void sub_000000014079D900(unsigned char nValue)
{
    unsigned char* pSettings = sub_0000000140E21140();
    sub_0000000140E34850(pSettings, nValue);
}
