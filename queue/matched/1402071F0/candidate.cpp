typedef void (*Callback_1402071F0)(void* pArg1, void* pArg2, void* pArg3, void* pArg4, void* pArg5, void* pArg6, int nArg7, void* pArg8, void* pArg9, void* pArg10);

void sub_0000000140206470(void* pArg1, void* pArg2, void* pArg3, void* pArg4, void* pArg5, void* pArg6, int nArg7, void* pArg8, void* pArg9, void* pArg10);   // 0x0000000140206470
void sub_0000000140206D30(void* pArg1, void* pArg2, int* pFirst, int* pSecond, void* pArg5, int* pThird, int* pFourth, void* pArg8, void* pArg9, Callback_1402071F0 pfnCallback, int nArg11, int nArg12);   // 0x0000000140206D30

// Runs 0x140206D30 with 0x140206470 as its callback, then moves the third and fourth results into the first and
// second and clears them.
// 0x00000001402071F0
void sub_00000001402071F0(void* pArg1, void* pArg2, void* pArg3, void* pUnused, int nArg5, int* pFirst, int* pSecond, int* pThird, int* pFourth)
{
    sub_0000000140206D30(pArg1, pArg2, pFirst, pSecond, nullptr, pThird, pFourth, nullptr, pArg3, sub_0000000140206470, 0, nArg5);
    *pFirst = *pThird;
    *pSecond = *pFourth;
    *pThird = 0;
    *pFourth = 0;
}
