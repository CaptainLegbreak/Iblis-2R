[[noreturn]] void _Xlength_error(const char* pszMessage);   // 0x00000001414B8D88

// 0x00000001414B2390
[[noreturn]] void sub_00000001414B2390()
{
    _Xlength_error("string too long");
}
