// Sets the running flag from a mode and remembers the mode as a flag; a change refreshes the panels and forgets the panel's point.
extern bool g_0000000141DD23AE;   // 0x0000000141DD23AE
extern int g_0000000141C7D150;   // 0x0000000141C7D150
void sub_00000001400A0CD0();   // 0x00000001400A0CD0
struct Pair_141DDF158
{
    float fX;
    float fY;
};
extern Pair_141DDF158 g_0000000141DDF158;   // 0x0000000141DDF158

// 0x00000001400A13D0
void sub_00000001400A13D0(int nMode)
{
    g_0000000141DD23AE = nMode == 1;
    if (nMode == g_0000000141C7D150)
        return;
    g_0000000141C7D150 = nMode != 0;
    sub_00000001400A0CD0();
    g_0000000141DDF158 = { 0, 0 };
}
