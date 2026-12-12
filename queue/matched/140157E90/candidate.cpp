extern int g_0000000141D68288;   // 0x0000000141D68288
extern int g_0000000141ED0454;   // 0x0000000141ED0454
struct Pair_141ECE430 { int nA; int nB; };
extern Pair_141ECE430 g_0000000141ECE430;   // 0x0000000141ECE430
bool sub_00000001400A1550(bool bA, bool bB);   // 0x00000001400A1550
// 0x0000000140157E90
void sub_0000000140157E90()
{
    if (!g_0000000141D68288)
        return;
    if (sub_00000001400A1550(false, true))
        return;
    if (g_0000000141ED0454)
        { g_0000000141ECE430.nA = 0; g_0000000141ECE430.nB = 0; }
    sub_00000001400A1550(true, false);
}
