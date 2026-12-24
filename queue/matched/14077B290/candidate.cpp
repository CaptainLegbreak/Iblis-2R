// Initialises the text parser: the hex digit value table (-1 for anything that is not a hex digit) and the table
// of characters that stop a plain string run (NUL, '"', '\\', '{' and '}').
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)
bool sub_0000000140783A30();   // 0x0000000140783A30
bool sub_0000000140782F40();   // 0x0000000140782F40
extern signed char g_0000000141E0CD90[256];      // 0x0000000141E0CD90
extern unsigned char g_0000000141CFAF80[256];   // 0x0000000141CFAF80
// 0x000000014077B290
bool sub_000000014077B290()
{
    if (!sub_0000000140783A30())
        return false;
    memset(g_0000000141E0CD90, 0xFF, sizeof(g_0000000141E0CD90));
    g_0000000141E0CD90['0'] = 0;
    g_0000000141E0CD90['1'] = 1;
    g_0000000141E0CD90['2'] = 2;
    g_0000000141E0CD90['3'] = 3;
    g_0000000141E0CD90['4'] = 4;
    g_0000000141E0CD90['5'] = 5;
    g_0000000141E0CD90['6'] = 6;
    g_0000000141E0CD90['7'] = 7;
    g_0000000141E0CD90['8'] = 8;
    g_0000000141E0CD90['9'] = 9;
    g_0000000141E0CD90['A'] = 10;
    g_0000000141E0CD90['B'] = 11;
    g_0000000141E0CD90['C'] = 12;
    g_0000000141E0CD90['D'] = 13;
    g_0000000141E0CD90['E'] = 14;
    g_0000000141E0CD90['F'] = 15;
    g_0000000141E0CD90['a'] = 10;
    g_0000000141E0CD90['b'] = 11;
    g_0000000141E0CD90['c'] = 12;
    g_0000000141E0CD90['d'] = 13;
    g_0000000141E0CD90['e'] = 14;
    g_0000000141E0CD90['f'] = 15;
    if (!sub_0000000140782F40())
        return false;
    memset(g_0000000141CFAF80, 0, sizeof(g_0000000141CFAF80));
    g_0000000141CFAF80[0] = 0xFF;
    g_0000000141CFAF80['}'] = 0xFF;
    g_0000000141CFAF80['{'] = 0xFF;
    g_0000000141CFAF80['\\'] = 0xFF;
    g_0000000141CFAF80['"'] = 0xFF;
    return true;
}
