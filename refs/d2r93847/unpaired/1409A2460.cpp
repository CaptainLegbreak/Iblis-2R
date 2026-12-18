// Stamps the object with the current performance counter (0x140A575F0) and returns it.

struct sub_00000001409A2460_Stamp
{
    long long nCounter;                              // +0x00
};

long long sub_0000000140A575F0();   // 0x0000000140A575F0

// 0x00000001409A2460
sub_00000001409A2460_Stamp* sub_00000001409A2460(sub_00000001409A2460_Stamp* pStamp)
{
    pStamp->nCounter = sub_0000000140A575F0();
    return pStamp;
}
