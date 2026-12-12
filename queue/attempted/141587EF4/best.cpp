// Microsoft UCRT _get_timezone (not a game target).
extern "C" int* __cdecl _errno();
extern "C" void __cdecl _invalid_parameter_noinfo();
extern long g_0000000141D66320;   // 0x0000000141D66320

// 0x0000000141587EF4
int sub_0000000141587EF4(long* pValue)
{
    if (!pValue)
    {
        *_errno() = 22;
        _invalid_parameter_noinfo();
        return 22;
    }
    *pValue = g_0000000141D66320;
    return 0;
}
