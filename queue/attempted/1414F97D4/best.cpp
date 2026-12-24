// Microsoft UCRT _get_timezone (not a game target).
extern "C" int* __cdecl _errno();
extern "C" void __cdecl _invalid_parameter_noinfo();
extern long g_0000000141C77120;   // 0x0000000141C77120

// 0x00000001414F97D4
int sub_00000001414F97D4(long* pValue)
{
    if (!pValue)
    {
        *_errno() = 22;
        _invalid_parameter_noinfo();
        return 22;
    }
    *pValue = g_0000000141C77120;
    return 0;
}
