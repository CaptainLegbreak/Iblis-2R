// A global's dynamic initializer, written as a plain function (match.py cannot mark the compiler's ??__E symbol):
// stores what 0x14122C2C0 returns in 0x142A9A328.

unsigned long long sub_000000014122C2C0();   // 0x000000014122C2C0
extern unsigned long long g_0000000142A9A328;   // 0x0000000142A9A328

// 0x000000014003E820
void sub_000000014003E820()
{
    g_0000000142A9A328 = sub_000000014122C2C0();
}
