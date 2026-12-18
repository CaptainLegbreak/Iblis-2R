// The vector's subscript error: throws through 0x1412ACDB0 (std::_Xout_of_range), which does not return.

[[noreturn]] void sub_00000001412ACDB0(const char* szMessage);   // 0x00000001412ACDB0

// 0x00000001419A6D90
void sub_00000001419A6D90()
{
    sub_00000001412ACDB0("invalid vector subscript");
}
