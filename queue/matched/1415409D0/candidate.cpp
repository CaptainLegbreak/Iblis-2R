[[noreturn]] void _Xlength_error(const char* pszMessage);   // 0x00000001415473C8

// 0x00000001415409D0
[[noreturn]] void sub_00000001415409D0()
{
    _Xlength_error("string too long");
}
