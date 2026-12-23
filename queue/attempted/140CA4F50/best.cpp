// 0x0000000140CA4F50
void CelDrawRleLightClipped(const unsigned char* pSrc, unsigned char* pDst, int nRows, int nPitch, int nX, int nClipLeft, int nClipRight, const unsigned char* pTable)
{
    const int nStartX = nX;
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
                nX = nStartX;
                pDst = pNext;
                pNext += nPitch;
            }
            else
            {
                pDst += nCode;
                nX += nCode;
            }
            continue;
        }
        ++pSrc;
        int nSkip = nClipLeft - nX;
        if (nSkip < 0)
            nSkip = 0;
        int nCount = nClipRight - nX;
        if (nCount > nCode)
            nCount = nCode;
        nCount -= nSkip;
        if (nCount > 0)
        {
            unsigned char* pRunDestination = pDst;
            pDst += nSkip;
            const unsigned char* pRunSource = pSrc;
            pSrc += nSkip;
            int nBlocks = nCount >> 3;
            switch (nCount & 7)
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
                    pDst += (nCount & 7);
                    pSrc += (nCount & 7);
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
            nX += nCode;
            pDst = pRunDestination + nCode;
            pSrc = pRunSource + nCode;
            continue;
        }
        nX += nCode;
        pDst += nCode;
        pSrc += nCode;
    }
}
