// A global's dynamic initializer, written as a plain function (match.py cannot mark the compiler's ??__E symbol):
// stores what 0x14122C2C0 returns in 0x142A9A1D0.

unsigned long long sub_000000014122C2C0();   // 0x000000014122C2C0
extern unsigned long long g_0000000142A9A1D0;   // 0x0000000142A9A1D0

// 0x000000014003E5A0
void sub_000000014003E5A0()
{
    g_0000000142A9A1D0 = sub_000000014122C2C0();
}
