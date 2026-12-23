#include <algorithm>

// The game's sprite cells: rows of runs, a byte below 0x80 counts the pixels that follow, 0x80 with a count skips that many and 0x80 alone ends the row.
extern "C" void* memcpy(void* pDst, const void* pSrc, unsigned long long nSize);

struct D2CelStrc
{
    unsigned int dwFlags;               // 0x00  bit 0: the rows go down, not up
    int nWidth;                         // 0x04
    int nHeight;                        // 0x08
    char unk0x0C[0x14];                 // 0x0C
    const unsigned char pData[1];       // 0x20
};

extern int gnGenericRle;   // 0x0000000141DEB844

void CelDrawRleLightBlend(const unsigned char* pSrc, unsigned char* pDst, int nRows, int nPitch, const unsigned char* pMap, const unsigned char* pBlend);   // 0x0000000140CA4720
void CelDrawRleLightBlendClipped(const unsigned char* pSrc, unsigned char* pDst, int nRows, int nPitch, int nX, int nClipLeft, int nClipRight, const unsigned char* pMap, const unsigned char* pBlend);   // 0x0000000140CA49D0
void CelDrawRleLightShiftClipped(const unsigned char* pSrc, unsigned char* pDst, int nRows, int nPitch, int nX, int nClipLeft, int nClipRight, const unsigned char* pOuter, const unsigned char* pInner);   // 0x0000000140CA4CE0
void CelDrawRleLightClipped(const unsigned char* pSrc, unsigned char* pDst, int nRows, int nPitch, int nX, int nClipLeft, int nClipRight, const unsigned char* pTable);   // 0x0000000140CA4F50
void CelDrawRleBlend(const unsigned char* pSrc, unsigned char* pDst, int nRows, int nPitch, const unsigned char* pBlend);   // 0x0000000140CA5170
void CelDrawRleBlendClipped(const unsigned char* pSrc, unsigned char* pDst, int nRows, int nPitch, int nX, int nClipLeft, int nClipRight, const unsigned char* pBlend);   // 0x0000000140CA53B0
void CelDrawRleShiftBlend(const unsigned char* pSrc, unsigned char* pDst, int nRows, int nPitch, const unsigned char* pMap, const unsigned char* pBlend);   // 0x0000000140CA4720
// iblis: differs the linker folded this one and its Light twin into one body
void CelDrawRleShiftBlendClipped(const unsigned char* pSrc, unsigned char* pDst, int nRows, int nPitch, int nX, int nClipLeft, int nClipRight, const unsigned char* pMap, const unsigned char* pBlend);   // 0x0000000140CA49D0
// iblis: differs the linker folded this one and its Light twin into one body
void CelDrawRleShiftClipped(const unsigned char* pSrc, unsigned char* pDst, int nRows, int nPitch, int nX, int nClipLeft, int nClipRight, const unsigned char* pTable);   // 0x0000000140CA4F50
// iblis: differs the linker folded this one and its Light twin into one body

__forceinline const unsigned char* CelSkipRleLines(const unsigned char* pData, int nLines)
{
    if (!nLines)
        return pData;
    for (;;)
    {
        const char nRun = *pData++;
        if (nRun < 0)
        {
            if (!(nRun & 0x7F) && !--nLines)
                break;
        }
        else
        {
            pData += nRun;
        }
    }
    return pData;
}

__forceinline void CelDrawRleLightShift(const unsigned char* pSrc, unsigned char* pDst, int nRows, int nPitch, const unsigned char* pOuter, const unsigned char* pInner)
{
    unsigned char* pNext = pDst + nPitch;
    for (;;)
    {
        char nCode = pSrc[0];
        if (nCode < 0)
        {
            ++pSrc;
            nCode &= 0x7F;
            if (!nCode)
            {
                if (!--nRows)
                    return;
                pDst = pNext;
                pNext += nPitch;
            }
            else
            {
                pDst += nCode;
            }
            continue;
        }
        ++pSrc;
        int nBlocks = nCode >> 3;
        switch (nCode & 7)
        {
            case 7:
                pDst[6] = pOuter[pInner[pSrc[6]]];
            case 6:
                pDst[5] = pOuter[pInner[pSrc[5]]];
            case 5:
                pDst[4] = pOuter[pInner[pSrc[4]]];
            case 4:
                pDst[3] = pOuter[pInner[pSrc[3]]];
            case 3:
                pDst[2] = pOuter[pInner[pSrc[2]]];
            case 2:
                pDst[1] = pOuter[pInner[pSrc[1]]];
            case 1:
                pDst[0] = pOuter[pInner[pSrc[0]]];
            case 0:
                pDst += (nCode & 7);
                pSrc += (nCode & 7);
                for (; nBlocks; --nBlocks)
                {
                    pDst[7] = pOuter[pInner[pSrc[7]]];
                    pDst[6] = pOuter[pInner[pSrc[6]]];
                    pDst[5] = pOuter[pInner[pSrc[5]]];
                    pDst[4] = pOuter[pInner[pSrc[4]]];
                    pDst[3] = pOuter[pInner[pSrc[3]]];
                    pDst[2] = pOuter[pInner[pSrc[2]]];
                    pDst[1] = pOuter[pInner[pSrc[1]]];
                    pDst[0] = pOuter[pInner[pSrc[0]]];
                    pDst += 8;
                    pSrc += 8;
                }
        }
    }
}

__forceinline void CelDrawRleLight(const unsigned char* pSrc, unsigned char* pDst, int nRows, int nPitch, const unsigned char* pTable)
{
    unsigned char* pNext = pDst + nPitch;
    for (;;)
    {
        char nCode = pSrc[0];
        if (nCode < 0)
        {
            ++pSrc;
            nCode &= 0x7F;
            if (!nCode)
            {
                if (!--nRows)
                    return;
                pDst = pNext;
                pNext += nPitch;
            }
            else
            {
                pDst += nCode;
            }
            continue;
        }
        ++pSrc;
        int nBlocks = nCode >> 3;
        switch (nCode & 7)
        {
            case 7:
                pDst[6] = pTable[pSrc[6]];
            case 6:
                pDst[5] = pTable[pSrc[5]];
            case 5:
                pDst[4] = pTable[pSrc[4]];
            case 4:
                pDst[3] = pTable[pSrc[3]];
            case 3:
                pDst[2] = pTable[pSrc[2]];
            case 2:
                pDst[1] = pTable[pSrc[1]];
            case 1:
                pDst[0] = pTable[pSrc[0]];
            case 0:
                pDst += (nCode & 7);
                pSrc += (nCode & 7);
                for (; nBlocks; --nBlocks)
                {
                    pDst[7] = pTable[pSrc[7]];
                    pDst[6] = pTable[pSrc[6]];
                    pDst[5] = pTable[pSrc[5]];
                    pDst[4] = pTable[pSrc[4]];
                    pDst[3] = pTable[pSrc[3]];
                    pDst[2] = pTable[pSrc[2]];
                    pDst[1] = pTable[pSrc[1]];
                    pDst[0] = pTable[pSrc[0]];
                    pDst += 8;
                    pSrc += 8;
                }
        }
    }
}

__forceinline void CelDrawRleShift(const unsigned char* pSrc, unsigned char* pDst, int nRows, int nPitch, const unsigned char* pTable)
{
    unsigned char* pNext = pDst + nPitch;
    for (;;)
    {
        char nCode = pSrc[0];
        if (nCode < 0)
        {
            ++pSrc;
            nCode &= 0x7F;
            if (!nCode)
            {
                if (!--nRows)
                    return;
                pDst = pNext;
                pNext += nPitch;
            }
            else
            {
                pDst += nCode;
            }
            continue;
        }
        ++pSrc;
        int nBlocks = nCode >> 3;
        switch (nCode & 7)
        {
            case 7:
                pDst[6] = pTable[pSrc[6]];
            case 6:
                pDst[5] = pTable[pSrc[5]];
            case 5:
                pDst[4] = pTable[pSrc[4]];
            case 4:
                pDst[3] = pTable[pSrc[3]];
            case 3:
                pDst[2] = pTable[pSrc[2]];
            case 2:
                pDst[1] = pTable[pSrc[1]];
            case 1:
                pDst[0] = pTable[pSrc[0]];
            case 0:
                pDst += (nCode & 7);
                pSrc += (nCode & 7);
                for (; nBlocks; --nBlocks)
                {
                    pDst[7] = pTable[pSrc[7]];
                    pDst[6] = pTable[pSrc[6]];
                    pDst[5] = pTable[pSrc[5]];
                    pDst[4] = pTable[pSrc[4]];
                    pDst[3] = pTable[pSrc[3]];
                    pDst[2] = pTable[pSrc[2]];
                    pDst[1] = pTable[pSrc[1]];
                    pDst[0] = pTable[pSrc[0]];
                    pDst += 8;
                    pSrc += 8;
                }
        }
    }
}

__forceinline void CelDrawRleCopy(const unsigned char* pSrc, unsigned char* pDst, int nRows, int nPitch)
{
    unsigned char* pNext = pDst + nPitch;
    for (;;)
    {
        char nCode = *pSrc++;
        if (nCode < 0)
        {
            nCode &= 0x7F;
            if (!nCode)
            {
                if (!--nRows)
                    return;
                pDst = pNext;
                pNext += nPitch;
            }
            else
            {
                pDst += nCode;
            }
        }
        else
        {
            memcpy(pDst, pSrc, nCode);
            pSrc += nCode;
            pDst += nCode;
        }
    }
}

__forceinline void CelDrawRleCopyClipped(const unsigned char* pSrc, unsigned char* pDst, int nRows, int nPitch, int nX, int nClipLeft, int nClipRight)
{
    const int nStartX = nX;
    unsigned char* pNext = pDst + nPitch;
    for (;;)
    {
        char nCode = *pSrc++;
        if (nCode < 0)
        {
            nCode &= 0x7F;
            if (!nCode)
            {
                if (!--nRows)
                    return;
                pDst = pNext;
                nX = nStartX;
                pNext += nPitch;
            }
            else
            {
                nX += nCode;
                pDst += nCode;
            }
        }
        else
        {
            int nSkip = nClipLeft - nX;
            if (nSkip < 0)
                nSkip = 0;
            int nEnd = nClipRight - nX;
            if (nEnd > nCode)
                nEnd = nCode;
            const int nCount = nEnd - nSkip;
            if (nCount > 0)
                memcpy(pDst + nSkip, pSrc + nSkip, nCount);
            nX += nCode;
            pSrc += nCode;
            pDst += nCode;
        }
    }
}

// 0x0000000140CA5670
void CelDrawRle(const D2CelStrc* pCel, unsigned char* pDest, int nX, int nLeft, int nRight, int nPitch, int nSkipRows, int nRows, const unsigned char* pMapA, const unsigned char* pBlend, const unsigned char* pMapB)
{
    const int nStartX = nX;
    const unsigned char* pSrc = CelSkipRleLines(pCel->pData, nSkipRows);
    const int nStride = (pCel->dwFlags & 1) ? nPitch : -nPitch;

    if (gnGenericRle)
    {
        unsigned char* pNextRow = pDest + nStride;
        for (;;)
        {
            char nCode = *pSrc++;
            if (nCode < 0)
            {
                nCode &= 0x7F;
                if (!nCode)
                {
                    nX = nStartX;
                    pDest = pNextRow;
                    pNextRow += nStride;
                    if (!--nRows)
                        return;
                }
                else
                {
                    nX += nCode;
                    pDest += nCode;
                }
                continue;
            }

            const unsigned char* pSrcEnd = pSrc + nCode;
            unsigned char* pDestEnd = pDest + nCode;
            int nCount = nCode;
            if (nLeft || nRight)
            {
                const int nSkip = std::max(0, nLeft - nX);
                const int nEnd = std::max(0, nRight - nX);
                if (nEnd < nCode)
                    nCount = nEnd;
                nCount -= nSkip;
                nCount = nCount <= 0 ? 0 : nCount;
                if (nCount)
                {
                    pDest += nSkip;
                    pSrc += nSkip;
                }
            }

            const unsigned char* pSrcStop = pSrc + nCount;
            if (pMapA)
            {
                if (pBlend)
                {
                    while (pSrc < pSrcStop)
                    {
                        *pDest = pBlend[pMapA[*pSrc] + (*pDest << 8)];
                        ++pSrc;
                        ++pDest;
                    }
                }
                else if (pMapB)
                {
                    while (pSrc < pSrcStop)
                    {
                        *pDest = pMapA[pMapB[*pSrc]];
                        ++pSrc;
                        ++pDest;
                    }
                }
                else
                {
                    while (pSrc < pSrcStop)
                    {
                        *pDest = pMapA[*pSrc];
                        ++pSrc;
                        ++pDest;
                    }
                }
            }
            else if (pMapB)
            {
                if (pBlend)
                {
                    while (pSrc < pSrcStop)
                    {
                        *pDest = pBlend[pMapB[*pSrc] + (*pDest << 8)];
                        ++pSrc;
                        ++pDest;
                    }
                }
                else
                {
                    while (pSrc < pSrcStop)
                    {
                        *pDest = pMapB[*pSrc];
                        ++pSrc;
                        ++pDest;
                    }
                }
            }
            else if (pBlend)
            {
                while (pSrc < pSrcStop)
                {
                    *pDest = pBlend[*pSrc + (*pDest << 8)];
                    ++pSrc;
                    ++pDest;
                }
            }
            else
            {
                while (pSrc < pSrcStop)
                {
                    *pDest = *pSrc;
                    ++pSrc;
                    ++pDest;
                }
            }

            nX += nCode;
            pSrc = pSrcEnd;
            pDest = pDestEnd;
        }
    }

    const int bUnclipped = (!nLeft && !nRight) || (nX >= nLeft && nX + pCel->nWidth < nRight);
    if (pMapA)
    {
        if (pBlend)
        {
            if (bUnclipped)
                CelDrawRleLightBlend(pSrc, pDest, nRows, nStride, pMapA, pBlend);
            else
                CelDrawRleLightBlendClipped(pSrc, pDest, nRows, nStride, nX, nLeft, nRight, pMapA, pBlend);
        }
        else if (pMapB)
        {
            if (bUnclipped)
                CelDrawRleLightShift(pSrc, pDest, nRows, nStride, pMapA, pMapB);
            else
                CelDrawRleLightShiftClipped(pSrc, pDest, nRows, nStride, nX, nLeft, nRight, pMapA, pMapB);
        }
        else
        {
            if (bUnclipped)
                CelDrawRleLight(pSrc, pDest, nRows, nStride, pMapA);
            else
                CelDrawRleLightClipped(pSrc, pDest, nRows, nStride, nX, nLeft, nRight, pMapA);
        }
    }
    else if (pMapB)
    {
        if (pBlend)
        {
            if (bUnclipped)
                CelDrawRleShiftBlend(pSrc, pDest, nRows, nStride, pMapB, pBlend);
            else
                CelDrawRleShiftBlendClipped(pSrc, pDest, nRows, nStride, nX, nLeft, nRight, pMapB, pBlend);
        }
        else
        {
            if (bUnclipped)
                CelDrawRleShift(pSrc, pDest, nRows, nStride, pMapB);
            else
                CelDrawRleShiftClipped(pSrc, pDest, nRows, nStride, nX, nLeft, nRight, pMapB);
        }
    }
    else if (pBlend)
    {
        if (bUnclipped)
            CelDrawRleBlend(pSrc, pDest, nRows, nStride, pBlend);
        else
            CelDrawRleBlendClipped(pSrc, pDest, nRows, nStride, nX, nLeft, nRight, pBlend);
    }
    else
    {
        if (bUnclipped)
            CelDrawRleCopy(pSrc, pDest, nRows, nStride);
        else
            CelDrawRleCopyClipped(pSrc, pDest, nRows, nStride, nX, nLeft, nRight);
    }
}
