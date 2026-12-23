// 0x0000000140CA4720
void CelDrawRleLightBlend(const unsigned char* pSrc, unsigned char* pDst, int nRows, int nPitch, const unsigned char* pMap, const unsigned char* pBlend)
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
                pDst += (nCode & 7);
                pSrc += (nCode & 7);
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
    }
}
