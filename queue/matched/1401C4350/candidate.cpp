typedef void (*Callback_1401C4350)(void* pArg1, void* pArg2, void* pArg3, void* pArg4, void* pArg5, void* pArg6, int nArg7, void* pArg8, void* pArg9, void* pArg10);

void sub_00000001401C3690(void* pArg1, void* pArg2, void* pArg3, void* pArg4, void* pArg5, void* pArg6, int nArg7, void* pArg8, void* pArg9, void* pArg10);   // 0x00000001401C3690
void sub_00000001401C3F50(void* pArg1, void* pArg2, int* pFirst, int* pSecond, void* pArg5, int* pThird, int* pFourth, void* pArg8, void* pArg9, Callback_1401C4350 pfnCallback, int nArg11, int nArg12);   // 0x00000001401C3F50

// Runs 0x1401C3F50 with 0x1401C3690 as its callback, then moves the third and fourth results into the first and
// second and clears them.
// 0x00000001401C4350
void sub_00000001401C4350(void* pArg1, void* pArg2, void* pArg3, void* pUnused, int nArg5, int* pFirst, int* pSecond, int* pThird, int* pFourth)
{
    sub_00000001401C3F50(pArg1, pArg2, pFirst, pSecond, nullptr, pThird, pFourth, nullptr, pArg3, sub_00000001401C3690, 0, nArg5);
    *pFirst = *pThird;
    *pSecond = *pFourth;
    *pThird = 0;
    *pFourth = 0;
}
