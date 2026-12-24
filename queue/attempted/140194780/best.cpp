void sub_00000001401946F0(void* pContext, int nX, int nY);   // 0x00000001401946F0

// 0x0000000140194780
void sub_0000000140194780(void* pContext, int nX, int nY, int nStepX, int nStepY)
{
    int nBaseX = nX / 5 * 5;
    int nBaseY = nY / 5 * 5;
    sub_00000001401946F0(pContext, nBaseX, nBaseY);
    sub_00000001401946F0(pContext, nBaseX + nStepX, nBaseY + nStepY);
    sub_00000001401946F0(pContext, nBaseX + 2 * nStepX, nBaseY + 2 * nStepY);
}
