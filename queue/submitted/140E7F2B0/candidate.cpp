// Forwards its five arguments to 0x140E7E8E0 with the mode 2.

void* sub_0000000140E7E8E0(void* pFirst, void* pSecond, void* pThird, void* pFourth, void* pFifth, int nMode);   // 0x0000000140E7E8E0

// 0x0000000140E7F2B0
void* sub_0000000140E7F2B0(void* pFirst, void* pSecond, void* pThird, void* pFourth, void* pFifth)
{
    return sub_0000000140E7E8E0(pFirst, pSecond, pThird, pFourth, pFifth, 2);
}
