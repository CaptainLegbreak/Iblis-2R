// Microsoft UCRT _get_fmode (not a game target).
extern "C" int* __cdecl _errno();
extern "C" void __cdecl _invalid_parameter_noinfo();
extern int g_0000000141C77C88;   // 0x0000000141C77C88

// 0x0000000141504C3C
int sub_0000000141504C3C(int* pValue)
{
    if (!pValue)
    {
        *_errno() = 22;
        _invalid_parameter_noinfo();
        return 22;
    }
    *pValue = g_0000000141C77C88;
    return 0;
}
