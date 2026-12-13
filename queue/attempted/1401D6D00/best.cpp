void sub_00000001401D6B50(void* pContext, int nX, int nY);   // 0x00000001401D6B50

// 0x00000001401D6D00
void sub_00000001401D6D00(void* pContext, int nX, int nY, int nStepX, int nStepY)
{
    int nBaseX = nX / 5 * 5;
    int nBaseY = nY / 5 * 5;
    sub_00000001401D6B50(pContext, nBaseX, nBaseY);
    sub_00000001401D6B50(pContext, nBaseX + nStepX, nBaseY + nStepY);
    sub_00000001401D6B50(pContext, nBaseX + 2 * nStepX, nBaseY + 2 * nStepY);
}
