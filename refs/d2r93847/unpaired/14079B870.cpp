// Passes the settings buffer (0x140E21140) and 0 to 0x140E13C00 (tail call).

unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140E13C00(unsigned char* pSettings, int nValue);   // 0x0000000140E13C00

// 0x000000014079B870
void sub_000000014079B870()
{
    unsigned char* pSettings = sub_0000000140E21140();
    sub_0000000140E13C00(pSettings, 0);
}
