// The string's length error: throws through 0x1412ACD8C (std::_Xlength_error), which does not return.

[[noreturn]] void sub_00000001412ACD8C(const char* szMessage);   // 0x00000001412ACD8C

// 0x00000001402A6280
void sub_00000001402A6280()
{
    sub_00000001412ACD8C("string too long");
}
