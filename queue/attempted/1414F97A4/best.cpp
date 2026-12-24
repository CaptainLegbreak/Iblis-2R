// Microsoft UCRT _get_dstbias (not a game target).
extern "C" int* __cdecl _errno();
extern "C" void __cdecl _invalid_parameter_noinfo();
extern long g_0000000141C77128;   // 0x0000000141C77128

// 0x00000001414F97A4
int sub_00000001414F97A4(long* pValue)
{
    if (!pValue)
    {
        *_errno() = 22;
        _invalid_parameter_noinfo();
        return 22;
    }
    *pValue = g_0000000141C77128;
    return 0;
}
