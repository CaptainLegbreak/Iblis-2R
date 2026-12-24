// Forwards its five arguments to 0x140DFB000 with the mode 16.

void* sub_0000000140DFB000(void* pFirst, void* pSecond, void* pThird, void* pFourth, void* pFifth, int nMode);   // 0x0000000140DFB000

// 0x0000000140DFB840
void* sub_0000000140DFB840(void* pFirst, void* pSecond, void* pThird, void* pFourth, void* pFifth)
{
    return sub_0000000140DFB000(pFirst, pSecond, pThird, pFourth, pFifth, 16);
}
