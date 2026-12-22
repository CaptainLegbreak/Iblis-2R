[[noreturn]] void _Xlength_error(const char* szMessage);   // 0x00000001415473C8

// 0x0000000141536100
[[noreturn]] void sub_0000000141536100()
{
    _Xlength_error("deque<T> too long");
}
