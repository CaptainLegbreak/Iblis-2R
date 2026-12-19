[[noreturn]] void _Xlength_error(const char* szMessage);   // 0x00000001415473C8

// 0x00000001401B4B70
void sub_00000001401B4B70()
{
    _Xlength_error("vector too long");
}
