// Forwards its four arguments to 0x140BF1430 with false as the fifth.

void sub_0000000140BF1430(void* pArg0, void* pArg1, void* pArg2, void* pArg3, bool bFlag);   // 0x0000000140BF1430

// 0x0000000140BF1410
void sub_0000000140BF1410(void* pArg0, void* pArg1, void* pArg2, void* pArg3)
{
    sub_0000000140BF1430(pArg0, pArg1, pArg2, pArg3, false);
}
