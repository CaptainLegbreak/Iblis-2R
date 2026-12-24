// Forwards its five arguments to 0x140DFA610 with the mode 1.

void* sub_0000000140DFA610(void* pFirst, void* pSecond, void* pThird, void* pFourth, void* pFifth, int nMode);   // 0x0000000140DFA610

// 0x0000000140DFAFC0
void* sub_0000000140DFAFC0(void* pFirst, void* pSecond, void* pThird, void* pFourth, void* pFifth)
{
    return sub_0000000140DFA610(pFirst, pSecond, pThird, pFourth, pFifth, 1);
}
