// Full primaryCodec338..447 DecodeCells +FirstCell217, DccTestBit645.
extern "C" void*memset(void*,int,unsigned long long);
using U64=unsigned long long;
struct D2DccHeaderStrc;
struct D2DccFrameStrc {int nVar0,nWidth,nHeight,nXOffset,nYOffset,nOptBytes;unsigned char*pOptData;int nCodedBytes;unsigned char*nCellsX;int nCellsY,bBottomUp;};
struct D2DccDirStrc {D2DccHeaderStrc*pHeader;D2DccFrameStrc*pFrames;int nMinX,nMinY,nBoxWidth,nBoxHeight,nDir,nFrames,nCells,nCellsTotal,nCellsPerRow;};
struct D2DccIterStrc {int nFrame,nWidth,nHeight,nX0,nY0;unsigned char*nCellsX;int nCellsY,nCellRow,nCell,nX,nY,nPixelRow,nPixel,nStepX,nStepY;};
static_assert(sizeof(D2DccFrameStrc)==56&&sizeof(D2DccIterStrc)==72,"real header-natural Win64 layout");
struct D2DccCellStrc {unsigned char*pColors,*pDst;int nPitch,nWidth,nHeight;};
// Read-only modern cursor PREFIX only: byte/bit-position fields consumed by this known routine.
// The full reader object is caller-owned; no cursor instantiated or full layout/body claimed.
struct D2CmpBitCursorStrc {char prefix[0x10];U64 byteOffset,bitOffset;};
struct D2CmpByteRunStrc {unsigned char*pData;int nCount;};
unsigned sub_00000001407CD480(D2CmpBitCursorStrc*,U64); // 0x00000001407CD480
int sub_0000000140CA2140(D2DccDirStrc*,D2DccIterStrc*); // 0x0000000140CA2140
// Both ordinary APIs OPAQUE; no preservation or helper parity assumptions.
inline unsigned CodecReadBits(int bits,D2CmpBitCursorStrc*c){return sub_00000001407CD480(c,bits);}
inline U64 DccGetBitPos(D2CmpBitCursorStrc*c){return c->byteOffset*8+c->bitOffset;}
inline int CodecDccFirstCell(D2DccDirStrc*d,D2DccIterStrc*i){if(!d->nFrames)return 0;memset(i,0,sizeof(*i));i->nFrame=-1;return sub_0000000140CA2140(d,i);}
inline int CodecDccNextCell(D2DccDirStrc*d,D2DccIterStrc*i){return sub_0000000140CA2140(d,i);}
extern const unsigned gdwBitMasks[32]={0x1,0x2,0x4,0x8,0x10,0x20,0x40,0x80,0x100,0x200,0x400,0x800,0x1000,0x2000,0x4000,0x8000,0x10000,0x20000,0x40000,0x80000,0x100000,0x200000,0x400000,0x800000,0x1000000,0x2000000,0x4000000,0x8000000,0x10000000,0x20000000,0x40000000,0x80000000}; // 0x000000014165ABB0
inline int DccTestBit(const unsigned*bits,int bit){return bits[bit>>5]&gdwBitMasks[bit&31];}
// Actual modern bit-position/output extent is U64, all nine source API slots retained.
// 0x0000000140CA2560
void sub_0000000140CA2560(D2DccDirStrc*pDir,D2DccCellStrc*pCells,D2CmpBitCursorStrc*pEqual,D2CmpBitCursorStrc*pMask,D2CmpBitCursorStrc*pEncoding,D2CmpBitCursorStrc*pRaw,D2CmpBitCursorStrc*pCode,D2CmpByteRunStrc*pRun,U64*pnBitsUsed)
{
    D2DccIterStrc tIt;
    unsigned char* pData = pRun->pData;
    const U64 nStart = DccGetBitPos(pCode);
    if (CodecDccFirstCell(pDir, &tIt))
    {
        do
        {
            unsigned int dwMask = 0xF;
            unsigned char* pPrev = pCells[tIt.nCell].pColors;
            if (pPrev)
            {
                if (pEqual && CodecReadBits(1, pEqual))
                {
                    continue;
                }
                dwMask = CodecReadBits(4, pMask);
            }

            int bRaw = 0;
            if (dwMask && pEncoding)
            {
                bRaw = CodecReadBits(1, pEncoding);
            }

            dwMask |= 0xFFFFFFF0;
            int i = 4;
            unsigned char nLast = 0;
            while (i--)
            {
                if (DccTestBit(&dwMask, i))
                {
                    unsigned char nColor;
                    if (bRaw)
                    {
                        nColor = (unsigned char)CodecReadBits(8, pRaw);
                        pData[i] = nColor;
                    }
                    else
                    {
                        nColor = nLast;
                        unsigned int nStep = 0xF;
                        while (nStep == 0xF)
                        {
                            nStep = CodecReadBits(4, pCode);
                            nColor += nStep;
                        }
                        pData[i] = nColor;
                    }

                    if (nLast == nColor)
                    {
                        int nSrc = i;
                        int nDst = -1;
                        for (;;)
                        {
                            ++nSrc;
                            while (!DccTestBit(&dwMask, nSrc))
                            {
                                ++nSrc;
                            }
                            if (nSrc >= 4)
                            {
                                break;
                            }
                            ++nDst;
                            while (!DccTestBit(&dwMask, nDst))
                            {
                                ++nDst;
                            }
                            pData[nDst] = pData[nSrc];
                        }
                        for (;;)
                        {
                            ++nDst;
                            while (!DccTestBit(&dwMask, nDst))
                            {
                                ++nDst;
                            }
                            if (nDst >= 4)
                            {
                                break;
                            }
                            pData[nDst] = 0;
                        }
                        while (i--)
                        {
                            if (!DccTestBit(&dwMask, i))
                            {
                                pData[i] = pPrev[i];
                            }
                        }
                        break;
                    }
                    nLast = nColor;
                }
                else
                {
                    pData[i] = pPrev[i];
                }
            }

            pCells[tIt.nCell].pColors = pData;
            pData += 4;
        }
        while (CodecDccNextCell(pDir, &tIt));
    }
    *pnBitsUsed = DccGetBitPos(pCode) - nStart;
    pRun->nCount = (int)(pData - pRun->pData);
}
