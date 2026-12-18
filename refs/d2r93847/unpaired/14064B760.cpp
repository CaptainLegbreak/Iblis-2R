// Runs 0x140E37D00 on the settings buffer (0x140E21140) and reports success.

unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140E37D00(unsigned char* pSettings);   // 0x0000000140E37D00

// 0x000000014064B760
bool sub_000000014064B760()
{
    sub_0000000140E37D00(sub_0000000140E21140());
    return true;
}
