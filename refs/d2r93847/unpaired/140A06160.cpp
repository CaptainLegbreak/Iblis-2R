// vector<bool>'s length error: throws through 0x1412ACD8C (std::_Xlength_error), which does not return.

[[noreturn]] void sub_00000001412ACD8C(const char* szMessage);   // 0x00000001412ACD8C

// 0x0000000140A06160
void sub_0000000140A06160()
{
    sub_00000001412ACD8C("vector<bool> too long");
}
