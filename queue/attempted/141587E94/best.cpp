// Microsoft UCRT _get_daylight (not a game target).
extern "C" int* __cdecl _errno();
extern "C" void __cdecl _invalid_parameter_noinfo();
extern int g_0000000141D66324;   // 0x0000000141D66324

// 0x0000000141587E94
int sub_0000000141587E94(int* pValue)
{
    if (!pValue)
    {
        *_errno() = 22;
        _invalid_parameter_noinfo();
        return 22;
    }
    *pValue = g_0000000141D66324;
    return 0;
}
