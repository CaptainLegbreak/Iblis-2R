// The string's position error: throws through 0x1412ACDB0 (std::_Xout_of_range), which does not return.

[[noreturn]] void sub_00000001412ACDB0(const char* szMessage);   // 0x00000001412ACDB0

// 0x000000014125B130
void sub_000000014125B130()
{
    sub_00000001412ACDB0("invalid string position");
}
