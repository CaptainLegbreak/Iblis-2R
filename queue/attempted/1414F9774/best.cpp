// Microsoft UCRT _get_daylight (not a game target).
extern "C" int* __cdecl _errno();
extern "C" void __cdecl _invalid_parameter_noinfo();
extern int g_0000000141C77124;   // 0x0000000141C77124

// 0x00000001414F9774
int sub_00000001414F9774(int* pValue)
{
    if (!pValue)
    {
        *_errno() = 22;
        _invalid_parameter_noinfo();
        return 22;
    }
    *pValue = g_0000000141C77124;
    return 0;
}
