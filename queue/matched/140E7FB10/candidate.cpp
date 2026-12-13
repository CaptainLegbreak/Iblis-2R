// Forwards its five arguments to 0x140E7F2D0 with the mode 16.

void* sub_0000000140E7F2D0(void* pFirst, void* pSecond, void* pThird, void* pFourth, void* pFifth, int nMode);   // 0x0000000140E7F2D0

// 0x0000000140E7FB10
void* sub_0000000140E7FB10(void* pFirst, void* pSecond, void* pThird, void* pFourth, void* pFifth)
{
    return sub_0000000140E7F2D0(pFirst, pSecond, pThird, pFourth, pFifth, 16);
}
