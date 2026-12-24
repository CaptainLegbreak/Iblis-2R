// Calls sub_0000000140DED7D0 with all five arguments and returns the value the fifth one points to.
void sub_0000000140DED7D0(void* pFirst, void* pSecond, void* pThird, void* pFourth, int* pnResult);   // 0x0000000140DED7D0

// 0x0000000140DED8A0
int sub_0000000140DED8A0(void* pFirst, void* pSecond, void* pThird, void* pFourth, int* pnResult)
{
    sub_0000000140DED7D0(pFirst, pSecond, pThird, pFourth, pnResult);
    return *pnResult;
}
