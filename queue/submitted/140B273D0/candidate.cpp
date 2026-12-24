int sub_0000000140BE0240(void* pA, void* pB, void* pC, void* pD, int nDropped);   // 0x0000000140BE0240

// 0x0000000140B273D0
int sub_0000000140B273D0(void* pA, void* pB, void* pC, void* pD)
{
    return sub_0000000140BE0240(pA, pB, pC, pD, 1) == 0;
}
