// A global's dynamic initializer, written as a plain function (match.py cannot mark the compiler's ??__E symbol):
// stores what 0x14122C2C0 returns in 0x143445C38.

unsigned long long sub_000000014122C2C0();   // 0x000000014122C2C0
extern unsigned long long g_0000000143445C38;   // 0x0000000143445C38

// 0x00000001400456C0
void sub_00000001400456C0()
{
    g_0000000143445C38 = sub_000000014122C2C0();
}
