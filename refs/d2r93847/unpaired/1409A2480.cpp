// Seconds elapsed since the stored counter (+0x00): 0x14122C280 converts the counter delta, divided by the double
// constant. Written from the disassembly.

long long sub_0000000140A575F0();   // 0x0000000140A575F0
unsigned long long sub_000000014122C280(long long nCounter);   // 0x000000014122C280

struct sub_00000001409A2480_Timer
{
    long long nStart;                                // +0x00
};

// 0x00000001409A2480
float sub_00000001409A2480(sub_00000001409A2480_Timer* pTimer)
{
    return static_cast<float>(static_cast<double>(static_cast<long long>(sub_000000014122C280(sub_0000000140A575F0() - pTimer->nStart))) / 1000000.0);
}
