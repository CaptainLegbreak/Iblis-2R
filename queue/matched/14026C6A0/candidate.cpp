struct D2FixedPoint { unsigned int x; unsigned int y; };
struct D2HeightContext { void* pData; char unknown[0x80-8]; float fCurrent; float fPrevious; };
void sub_000000014028BD30(void* pData, D2FixedPoint point, D2FixedPoint* pOutput, unsigned char* pHeight); // 0x000000014028BD30
struct Mover_14026C0B0;
void sub_000000014026C0B0(Mover_14026C0B0* pThis, float fValue);   // 0x000000014026C0B0
// 0x000000014026C6A0
void sub_000000014026C6A0(D2HeightContext* pContext, int nX, int nY, int bInitialize)
{
    if (!pContext) return;
    D2FixedPoint point = {(static_cast<unsigned int>(nX)<<16)+0x8000, (static_cast<unsigned int>(nY)<<16)+0x8000};
    D2FixedPoint output;
    unsigned char nHeight;
    sub_000000014028BD30(pContext->pData, point, &output, &nHeight);
    if (bInitialize)
    {
        float fHeight = static_cast<float>(nHeight & 0x3F);
        pContext->fCurrent = fHeight;
        pContext->fPrevious = fHeight;
    }
    else sub_000000014026C0B0((Mover_14026C0B0*)pContext, static_cast<float>(nHeight));
}
