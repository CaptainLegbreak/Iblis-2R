// Microsoft UCRT _get_fmode (not a game target).
extern "C" int* __cdecl _errno();
extern "C" void __cdecl _invalid_parameter_noinfo();
extern int g_0000000141D66E90;   // 0x0000000141D66E90

// 0x00000001415932FC
int sub_00000001415932FC(int* pValue)
{
    if (!pValue)
    {
        *_errno() = 22;
        _invalid_parameter_noinfo();
        return 22;
    }
    *pValue = g_0000000141D66E90;
    return 0;
}
