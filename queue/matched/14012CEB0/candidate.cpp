extern int g_0000000141C79064;   // 0x0000000141C79064
extern int g_0000000141DE117C;   // 0x0000000141DE117C
struct Pair_141DDF158 { int nA; int nB; };
extern Pair_141DDF158 g_0000000141DDF158;   // 0x0000000141DDF158
bool sub_0000000140090E20(bool bA, bool bB);   // 0x0000000140090E20
// 0x000000014012CEB0
void sub_000000014012CEB0()
{
    if (!g_0000000141C79064)
        return;
    if (sub_0000000140090E20(false, true))
        return;
    if (g_0000000141DE117C)
        { g_0000000141DDF158.nA = 0; g_0000000141DDF158.nB = 0; }
    sub_0000000140090E20(true, false);
}
