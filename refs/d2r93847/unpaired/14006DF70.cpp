// A global's dynamic initializer, written as a plain function (match.py cannot mark the compiler's ??__E symbol):
// stores 0x14122C280 of the performance counter (0x140A575F0) in 0x143B41868.

long long sub_0000000140A575F0();   // 0x0000000140A575F0
unsigned long long sub_000000014122C280(long long nCounter);   // 0x000000014122C280
extern unsigned long long g_0000000143B41868;   // 0x0000000143B41868

// 0x000000014006DF70
void sub_000000014006DF70()
{
    g_0000000143B41868 = sub_000000014122C280(sub_0000000140A575F0());
}
