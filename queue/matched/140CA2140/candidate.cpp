// Complete Codex Codec.cpp162 CodecDccNextCell, D2CmpCache.h62/81/96.
// Independently identified by full source-knownCA2B00 first/next iterator calls.
// Pixel base nCellsX is an actual pointer in Win64; all other original logical fields retained.
struct D2DccHeaderStrc;
struct D2DccFrameStrc {int nVar0,nWidth,nHeight,nXOffset,nYOffset,nOptBytes;unsigned char*pOptData;int nCodedBytes;unsigned char*nCellsX;int nCellsY,bBottomUp;};
struct D2DccDirStrc {D2DccHeaderStrc*pHeader;D2DccFrameStrc*pFrames;int nMinX,nMinY,nBoxWidth,nBoxHeight,nDir,nFrames,nCells,nCellsTotal,nCellsPerRow;};
struct D2DccIterStrc {int nFrame,nWidth,nHeight,nX0,nY0;unsigned char*nCellsX;int nCellsY,nCellRow,nCell,nX,nY,nPixelRow,nPixel,nStepX,nStepY;};
static_assert(sizeof(D2DccFrameStrc)==56&&sizeof(D2DccIterStrc)==72,"real header-natural Win64 layout");
// 0x0000000140CA2140
int sub_0000000140CA2140(D2DccDirStrc* __restrict pDir,D2DccIterStrc* __restrict pIt)
{
    pIt->nX += pIt->nStepX;
    if (pIt->nX < pIt->nWidth)
    {
        pIt->nPixel += pIt->nStepX;
        ++pIt->nCell;
        pIt->nStepX = pIt->nX + 5 < pIt->nWidth ? 4 : pIt->nWidth - pIt->nX;
        return 1;
    }

    pIt->nY += pIt->nStepY;
    if (pIt->nY < pIt->nHeight)
    {
        const int nRemX = -(pIt->nX0 % 4);
        pIt->nX = 0;
        pIt->nStepX = nRemX + 5 < pIt->nWidth ? nRemX + 4 : pIt->nWidth;
        pIt->nPixelRow += pIt->nCellsY * pIt->nStepY;
        pIt->nPixel = pIt->nPixelRow;
        pIt->nCellRow += pDir->nCellsPerRow;
        pIt->nCell = pIt->nCellRow;
        pIt->nStepY = pIt->nY + 5 < pIt->nHeight ? 4 : pIt->nHeight - pIt->nY;
        return 1;
    }

    ++pIt->nFrame;
    D2DccFrameStrc* pFrame = &pDir->pFrames[pIt->nFrame];
    for (; pIt->nFrame < pDir->nFrames; ++pIt->nFrame, ++pFrame)
    {
        if (pFrame->nWidth && pFrame->nHeight)
        {
            pIt->nWidth = pFrame->nWidth;
            pIt->nHeight = pFrame->nHeight;
            pIt->nX0 = pFrame->nXOffset - pDir->nMinX;
            pIt->nY0 = pFrame->nYOffset - pDir->nMinY - (pFrame->bBottomUp ? 0 : pFrame->nHeight);
            pIt->nCellsX = pFrame->nCellsX;
            pIt->nCellsY = pFrame->nCellsY;
            pIt->nCellRow = pIt->nY0 / 4 * pDir->nCellsPerRow + pIt->nX0 / 4;
            pIt->nCell = pIt->nCellRow;
            pIt->nX = 0;
            pIt->nY = 0;
            pIt->nPixelRow = 0;
            pIt->nPixel = 0;
            const int nRemX = -(pIt->nX0 % 4);
            const int nRemY = -(pIt->nY0 % 4);
            pIt->nStepX = nRemX + 5 < pIt->nWidth ? nRemX + 4 : pIt->nWidth;
            pIt->nStepY = nRemY + 5 < pIt->nHeight ? nRemY + 4 : pIt->nHeight;
            return 1;
        }
    }

    return 0;
}
