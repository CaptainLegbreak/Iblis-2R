// 0x000000014121BC30  the current time in milliseconds
// D2R-only: the performance counter (0x140A575F0) converted by 0x14122C280 (microseconds), divided by 1000.

long long sub_0000000140A575F0();   // 0x0000000140A575F0
unsigned long long sub_000000014122C280(long long nCounter);   // 0x000000014122C280

// 0x000000014121BC30
long long sub_000000014121BC30()
{
    return (long long)sub_000000014122C280(sub_0000000140A575F0()) / 1000;
}
