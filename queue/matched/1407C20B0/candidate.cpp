[[noreturn]] void _Xlength_error(const char* szMessage);   // 0x00000001415473C8

// 0x00000001407C20B0
void sub_00000001407C20B0()
{
    _Xlength_error("string too long");
}
