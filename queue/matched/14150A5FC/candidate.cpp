extern "C" unsigned __int64 __security_cookie; // 0x14189C178
extern unsigned long long g_0000000141C77C08;   // 0x0000000141C77C08

// 0x000000014150A5FC
int sub_000000014150A5FC()
{
    return g_0000000141C77C08 == (__security_cookie | 1);
}
