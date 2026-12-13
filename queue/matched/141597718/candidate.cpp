extern "C" unsigned __int64 __security_cookie; // 0x14198B178
extern unsigned long long g_0000000141D66848;   // 0x0000000141D66848

// 0x0000000141597718
int sub_0000000141597718()
{
    return g_0000000141D66848 == (__security_cookie | 1);
}
