// Calls sub_0000000140E27060 with 1 and 2 as the last two arguments and returns 0xD.
void sub_0000000140E27060(void* pFirst, void* pSecond, int nThird, int nFourth);   // 0x0000000140E27060

// 0x0000000140E27360
int sub_0000000140E27360(void* pFirst, void* pSecond)
{
    sub_0000000140E27060(pFirst, pSecond, 1, 2);
    return 0xD;
}
