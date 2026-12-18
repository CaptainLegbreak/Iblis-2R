// Runs 0x140667E20 when 0x140667E30 allows it, resets the object 0x140E21140 returns, then calls 0x1409F00C0;
// returns false. Written from the disassembly.

struct sub_0000000140E37490_Self;

bool sub_0000000140667E30();   // 0x0000000140667E30
void sub_0000000140667E20();   // 0x0000000140667E20
unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140E37490(sub_0000000140E37490_Self* pSelf);   // 0x0000000140E37490
void sub_00000001409F00C0();   // 0x00000001409F00C0

// 0x000000014064B700
bool sub_000000014064B700()
{
    if (sub_0000000140667E30())
    {
        sub_0000000140667E20();
    }

    // non-original cast: the verified prototypes disagree on the object's type (byte pointer vs E37490's self)
    sub_0000000140E37490(reinterpret_cast<sub_0000000140E37490_Self*>(sub_0000000140E21140()));
    sub_00000001409F00C0();
    return false;
}
