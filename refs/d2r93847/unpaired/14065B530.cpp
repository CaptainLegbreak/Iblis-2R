unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140E347C0(unsigned char* pSettings, unsigned char nValue);   // 0x0000000140E347C0

// 0x000000014065B530
void sub_000000014065B530(unsigned char nValue)
{
    unsigned char* pSettings = sub_0000000140E21140();
    sub_0000000140E347C0(pSettings, nValue);
}
