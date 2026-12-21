// Initialises the text parser: the hex digit value table (-1 for anything that is not a hex digit) and the table
// of characters that stop a plain string run (NUL, '"', '\\', '{' and '}').
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)
bool sub_00000001407F4B50();   // 0x00000001407F4B50
bool sub_00000001407F4060();   // 0x00000001407F4060
extern signed char g_0000000141EFC000[256];      // 0x0000000141EFC000
extern unsigned char g_0000000141DEA180[256];   // 0x0000000141DEA180
// 0x00000001407EC3B0
bool sub_00000001407EC3B0()
{
    if (!sub_00000001407F4B50())
        return false;
    memset(g_0000000141EFC000, 0xFF, sizeof(g_0000000141EFC000));
    g_0000000141EFC000['0'] = 0;
    g_0000000141EFC000['1'] = 1;
    g_0000000141EFC000['2'] = 2;
    g_0000000141EFC000['3'] = 3;
    g_0000000141EFC000['4'] = 4;
    g_0000000141EFC000['5'] = 5;
    g_0000000141EFC000['6'] = 6;
    g_0000000141EFC000['7'] = 7;
    g_0000000141EFC000['8'] = 8;
    g_0000000141EFC000['9'] = 9;
    g_0000000141EFC000['A'] = 10;
    g_0000000141EFC000['B'] = 11;
    g_0000000141EFC000['C'] = 12;
    g_0000000141EFC000['D'] = 13;
    g_0000000141EFC000['E'] = 14;
    g_0000000141EFC000['F'] = 15;
    g_0000000141EFC000['a'] = 10;
    g_0000000141EFC000['b'] = 11;
    g_0000000141EFC000['c'] = 12;
    g_0000000141EFC000['d'] = 13;
    g_0000000141EFC000['e'] = 14;
    g_0000000141EFC000['f'] = 15;
    if (!sub_00000001407F4060())
        return false;
    memset(g_0000000141DEA180, 0, sizeof(g_0000000141DEA180));
    g_0000000141DEA180[0] = 0xFF;
    g_0000000141DEA180['}'] = 0xFF;
    g_0000000141DEA180['{'] = 0xFF;
    g_0000000141DEA180['\\'] = 0xFF;
    g_0000000141DEA180['"'] = 0xFF;
    return true;
}
