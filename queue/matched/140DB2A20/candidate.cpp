// Forwards its three arguments to sub_0000000140DB2640 with the three trailing arguments zero.
int sub_0000000140DB2640(void* pFirst, void* pSecond, void* pThird, int nFourth, void* pFifth, void* pSixth);   // 0x0000000140DB2640

// 0x0000000140DB2A20
int sub_0000000140DB2A20(void* pFirst, void* pSecond, void* pThird)
{
    return sub_0000000140DB2640(pFirst, pSecond, pThird, 0, nullptr, nullptr);
}
