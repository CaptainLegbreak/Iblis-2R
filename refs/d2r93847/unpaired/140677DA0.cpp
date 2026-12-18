// Passes the settings buffer (0x140E21140) to 0x140E1EA00 (tail call).

unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140E1EA00(unsigned char* pSettings);   // 0x0000000140E1EA00

// 0x0000000140677DA0
void sub_0000000140677DA0()
{
    sub_0000000140E1EA00(sub_0000000140E21140());
}
