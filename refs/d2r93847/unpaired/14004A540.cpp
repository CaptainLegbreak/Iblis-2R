// A global's dynamic initializer, written as a plain function (match.py cannot mark the compiler's ??__E symbol):
// stores 0x14122C280 of the performance counter (0x140A575F0) in 0x1434C54C0.

long long sub_0000000140A575F0();   // 0x0000000140A575F0
unsigned long long sub_000000014122C280(long long nCounter);   // 0x000000014122C280
extern unsigned long long g_00000001434C54C0;   // 0x00000001434C54C0

// 0x000000014004A540
void sub_000000014004A540()
{
    g_00000001434C54C0 = sub_000000014122C280(sub_0000000140A575F0());
}
