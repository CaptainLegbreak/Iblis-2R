// True when 0x140E234A0 reports false for the settings buffer (0x140E21140).

unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
bool sub_0000000140E234A0(unsigned char* pSettings);   // 0x0000000140E234A0

// 0x000000014148C3E0
bool sub_000000014148C3E0()
{
    return !sub_0000000140E234A0(sub_0000000140E21140());
}
