void sub_00000001407E7FD0(void* pFirst, int nSecond, void* pThird, int nFourth);   // 0x00000001407E7FD0

// 0x00000001408090A0
void sub_00000001408090A0(void* pThis, void* pFirst, int nSecond, void* pThird, int* pFourth)
{
    sub_00000001407E7FD0(pFirst, nSecond, pThird, *pFourth);
}
