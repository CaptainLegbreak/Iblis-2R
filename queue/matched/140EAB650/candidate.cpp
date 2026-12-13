// Calls sub_0000000140EAB330 with 1 and 3 as the last two arguments and returns 0xD.
void sub_0000000140EAB330(void* pFirst, void* pSecond, int nThird, int nFourth);   // 0x0000000140EAB330

// 0x0000000140EAB650
int sub_0000000140EAB650(void* pFirst, void* pSecond)
{
    sub_0000000140EAB330(pFirst, pSecond, 1, 3);
    return 0xD;
}
