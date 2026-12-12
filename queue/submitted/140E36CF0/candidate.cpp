// Forwards its three arguments to sub_0000000140E36910 with the three trailing arguments zero.
int sub_0000000140E36910(void* pFirst, void* pSecond, void* pThird, int nFourth, void* pFifth, void* pSixth);   // 0x0000000140E36910

// 0x0000000140E36CF0
int sub_0000000140E36CF0(void* pFirst, void* pSecond, void* pThird)
{
    return sub_0000000140E36910(pFirst, pSecond, pThird, 0, nullptr, nullptr);
}
