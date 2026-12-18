// Resets the elapsed time (0x1434C6EE8) and records the start counter (0x1434C6EE0); always true.

long long sub_0000000140A575F0();   // 0x0000000140A575F0
extern double g_00000001434C6EE8;   // 0x00000001434C6EE8
extern long long g_00000001434C6EE0;   // 0x00000001434C6EE0

// 0x0000000140A3C630
bool sub_0000000140A3C630()
{
    g_00000001434C6EE8 = 0.0;
    g_00000001434C6EE0 = sub_0000000140A575F0();
    return true;
}
