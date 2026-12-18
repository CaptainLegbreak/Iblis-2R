unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140E33C00(unsigned char* pSettings, unsigned char nValue);   // 0x0000000140E33C00

// 0x000000014065B510
void sub_000000014065B510(int nValue)
{
    unsigned char* pSettings = sub_0000000140E21140();
    sub_0000000140E33C00(pSettings, (unsigned char)nValue);
}
