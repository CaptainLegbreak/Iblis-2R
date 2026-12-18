// Forwards to 0x1402310B0 with two zero arguments and the 16-bit fifth argument; 0 when the first or fourth
// argument is null. Written from the disassembly.

int sub_00000001402310B0(void* pArg1, void* pArg2, void* pArg3, void* pArg4, int nZero5, int nZero6, unsigned short nArg7);   // 0x00000001402310B0

// 0x0000000140230FF0
int sub_0000000140230FF0(void* pArg1, void* pArg2, void* pArg3, void* pArg4, unsigned short nArg5)
{
    if (!pArg1 || !pArg4)
        return 0;
    return sub_00000001402310B0(pArg1, pArg2, pArg3, pArg4, 0, 0, nArg5);
}
