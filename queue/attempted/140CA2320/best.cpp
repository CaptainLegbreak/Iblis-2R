// Full primaryCodec.cpp581 DecodeCell +329 GetRunBits, D2CmpCache126 Cell.
extern "C" void*memcpy(void*,const void*,unsigned long long);
extern "C" void*memset(void*,int,unsigned long long);
struct D2CmpBitCursorStrc; // Opaque modern reader cursor, never reconstructed or instantiated.
struct D2DccCellStrc {unsigned char*pColors,*pDst;int nPitch,nWidth,nHeight;};
static_assert(sizeof(D2DccCellStrc)==32,"actual natural Win64 cell extent");
unsigned sub_00000001407CD480(D2CmpBitCursorStrc*,unsigned long long); // 0x00000001407CD480
// Ordinary opaque DccReadBits role: source-known parent reads32/2/28 then frame field widths with same cursor.
inline unsigned CodecReadBits(int bits,D2CmpBitCursorStrc*cursor){return sub_00000001407CD480(cursor,bits);}
inline int CodecGetRunBits(const unsigned char*bytes){int bits;for(bits=0;(1<<bits)+1<=4&&bytes[1<<bits]!=bytes[(1<<bits)-1];++bits){}return bits;}
// Actual five used modern slots reordered from classic; all retained. Reader index is signed INT view of bounded0..3 value.
// 0x0000000140CA2320
void sub_0000000140CA2320(D2DccCellStrc*pCell,D2CmpBitCursorStrc*pCursor,D2DccCellStrc*pPrev,D2CmpBitCursorStrc*pEqual,unsigned char**ppRun)
{
    if (pEqual && pPrev->pColors && CodecReadBits(1, pEqual))
    {
        if (pCell->nWidth == pPrev->nWidth && pCell->nHeight == pPrev->nHeight)
        {
            // Equivalent operand order for the same two real pointer members; no alias or clobber assumption.
            if (pPrev->pDst != pCell->pDst)
            {
                unsigned char abTemp[5][5];
                unsigned char* pSrc = pPrev->pDst;
                unsigned char* pTempIn = abTemp[0];
                for (int y = 0; y < pCell->nHeight; ++y)
                {
                    memcpy(pTempIn, pSrc, pCell->nWidth);
                    pTempIn += 5;
                    pSrc += pPrev->nPitch;
                }

                unsigned char* pDst = pCell->pDst;
                const unsigned char* pTempOut = abTemp[0];
                for (int y = 0; y < pCell->nHeight; ++y, pTempOut += 5)
                {
                    memcpy(pDst, pTempOut, pCell->nWidth);
                    pDst += pCell->nPitch;
                }
            }
        }
        else
        {
            unsigned char* pDst = pCell->pDst;
            for (int y = 0; y < pCell->nHeight; ++y)
            {
                memset(pDst, 0, pCell->nWidth);
                pDst += pCell->nPitch;
            }
        }
        return;
    }

    unsigned char* pRow = pCell->pDst;
    const int nBits = CodecGetRunBits(pCell->pColors);
    if (!nBits)
    {
        const int nColor = **ppRun;
        for (int y = 0; y < pCell->nHeight; ++y)
        {
            memset(pRow, nColor, pCell->nWidth);
            pRow += pCell->nPitch;
        }
    }
    else
    {
        for (int y = 0; y < pCell->nHeight; ++y)
        {
            for (int x = 0; x < pCell->nWidth; ++x)
            {
                pRow[x] = (*ppRun)[static_cast<int>(CodecReadBits(nBits, pCursor))];
            }
            pRow += pCell->nPitch;
        }
    }
    *ppRun += 4;
}
