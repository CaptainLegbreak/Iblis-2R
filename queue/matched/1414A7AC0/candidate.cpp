[[noreturn]] void _Xlength_error(const char* szMessage);   // 0x00000001414B8D88

// 0x00000001414A7AC0
[[noreturn]] void sub_00000001414A7AC0()
{
    _Xlength_error("deque<T> too long");
}
