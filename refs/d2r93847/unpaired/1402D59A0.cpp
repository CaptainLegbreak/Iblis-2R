// Runs 0x140180A80, then 0x1401803D0 with false, and reports success.

void sub_0000000140180A80();   // 0x0000000140180A80
void sub_00000001401803D0(bool bFlag);   // 0x00000001401803D0

// 0x00000001402D59A0
bool sub_00000001402D59A0()
{
    sub_0000000140180A80();
    sub_00000001401803D0(false);
    return true;
}
