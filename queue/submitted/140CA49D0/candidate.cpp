// 0x0000000140CA49D0
void CelDrawRleLightBlendClipped(const unsigned char* pSrc, unsigned char* pDst, int nRows, int nPitch, int nX, int nClipLeft, int nClipRight, const unsigned char* pMap, const unsigned char* pBlend)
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
                nX += nCode;
                pDst += nCode;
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
            const unsigned char* pRunSource = pSrc;
            unsigned char* pRunDestination = pDst;
            pSrc += nSkip;
            pDst += nSkip;
            int nBlocks = nCount >> 3;
            switch (nCount & 7)
            {
                case 7:
                    pDst[6] = pBlend[(pDst[6] << 8) + pMap[pSrc[6]]];
                case 6:
                    pDst[5] = pBlend[(pDst[5] << 8) + pMap[pSrc[5]]];
                case 5:
                    pDst[4] = pBlend[(pDst[4] << 8) + pMap[pSrc[4]]];
                case 4:
                    pDst[3] = pBlend[(pDst[3] << 8) + pMap[pSrc[3]]];
                case 3:
                    pDst[2] = pBlend[(pDst[2] << 8) + pMap[pSrc[2]]];
                case 2:
                    pDst[1] = pBlend[(pDst[1] << 8) + pMap[pSrc[1]]];
                case 1:
                    pDst[0] = pBlend[(pDst[0] << 8) + pMap[pSrc[0]]];
                case 0:
                    pDst += (nCount & 7);
                    pSrc += (nCount & 7);
                    for (; nBlocks; --nBlocks)
                    {
                        pDst[7] = pBlend[(pDst[7] << 8) + pMap[pSrc[7]]];
                        pDst[6] = pBlend[(pDst[6] << 8) + pMap[pSrc[6]]];
                        pDst[5] = pBlend[(pDst[5] << 8) + pMap[pSrc[5]]];
                        pDst[4] = pBlend[(pDst[4] << 8) + pMap[pSrc[4]]];
                        pDst[3] = pBlend[(pDst[3] << 8) + pMap[pSrc[3]]];
                        pDst[2] = pBlend[(pDst[2] << 8) + pMap[pSrc[2]]];
                        pDst[1] = pBlend[(pDst[1] << 8) + pMap[pSrc[1]]];
                        pDst[0] = pBlend[(pDst[0] << 8) + pMap[pSrc[0]]];
                        pDst += 8;
                        pSrc += 8;
                    }
            }
            nX += nCode;
            pSrc = pRunSource + nCode;
            pDst = pRunDestination + nCode;
            continue;
        }
        nX += nCode;
        pSrc += nCode;
        pDst += nCode;
    }
}
