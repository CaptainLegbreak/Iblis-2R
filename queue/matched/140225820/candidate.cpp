struct D2FixedPoint { unsigned int x; unsigned int y; };
struct D2HeightContext { void* pData; char unknown[0x80-8]; float fCurrent; float fPrevious; };
void sub_0000000140244D00(void* pData, D2FixedPoint point, D2FixedPoint* pOutput, unsigned char* pHeight); // 0x0000000140244D00
struct Mover_140225230;
void sub_0000000140225230(Mover_140225230* pThis, float fValue);   // 0x0000000140225230
// 0x0000000140225820
void sub_0000000140225820(D2HeightContext* pContext, int nX, int nY, int bInitialize)
{
    if (!pContext) return;
    D2FixedPoint point = {(static_cast<unsigned int>(nX)<<16)+0x8000, (static_cast<unsigned int>(nY)<<16)+0x8000};
    D2FixedPoint output;
    unsigned char nHeight;
    sub_0000000140244D00(pContext->pData, point, &output, &nHeight);
    if (bInitialize)
    {
        float fHeight = static_cast<float>(nHeight & 0x3F);
        pContext->fCurrent = fHeight;
        pContext->fPrevious = fHeight;
    }
    else sub_0000000140225230((Mover_140225230*)pContext, static_cast<float>(nHeight));
}
