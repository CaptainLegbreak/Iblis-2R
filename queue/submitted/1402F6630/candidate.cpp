struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2CoordStrc
{
    int nX;                              // 0x00
    int nY;                              // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};

struct D2DrlgLinkStrc
{
    void* pfLinker;                         // 0x00
    int nLevel;                             // 0x08
    int nLevelLink;                         // 0x0C
    int nLevelLinkEx;                       // 0x10
};

struct D2DrlgLevelLinkDataStrc
{
    D2SeedStrc pSeed;                       // 0x00
    D2CoordStrc pLevelCoord[15];            // 0x08
    D2DrlgLinkStrc* pLink;                  // 0xF8
    int nRand[4][15];                       // 0x100
    int nIteration;                         // 0x1F0
    int nCurrentLevel;                      // 0x1F4
};

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}

// Puts a level beside the one it links to, on the next of the four sides and at the next of the side's two ends; the first
// ones are rolled. The level lies along the side. 0 once everything has been tried.
// 0x00000001402F6630
int sub_00000001402F6630(void* pUnused, D2DrlgLevelLinkDataStrc* pLevelLinkData)
{
    if (pLevelLinkData->nRand[1][pLevelLinkData->nIteration] == -1)
    {
        pLevelLinkData->nRand[1][pLevelLinkData->nIteration] = SEED_RollRandomNumber(&pLevelLinkData->pSeed) & 3;
        pLevelLinkData->nRand[0][pLevelLinkData->nIteration] = pLevelLinkData->nRand[1][pLevelLinkData->nIteration];
        pLevelLinkData->nRand[3][pLevelLinkData->nIteration] = SEED_RollRandomNumber(&pLevelLinkData->pSeed) & 1;
        pLevelLinkData->nRand[2][pLevelLinkData->nIteration] = pLevelLinkData->nRand[3][pLevelLinkData->nIteration];
    }
    else
    {
        int nSide = pLevelLinkData->nRand[0][pLevelLinkData->nIteration];
        int nEnd = pLevelLinkData->nRand[2][pLevelLinkData->nIteration];
        nSide = (nSide + nEnd) % 4;
        nEnd = (nEnd + 1) % 2;
        if (nSide == pLevelLinkData->nRand[1][pLevelLinkData->nIteration] && nEnd == pLevelLinkData->nRand[3][pLevelLinkData->nIteration])
            return 0;
        pLevelLinkData->nRand[0][pLevelLinkData->nIteration] = nSide;
        pLevelLinkData->nRand[2][pLevelLinkData->nIteration] = nEnd;
    }

    pLevelLinkData->pLevelCoord[pLevelLinkData->nIteration].nWidth = pLevelLinkData->nRand[0][pLevelLinkData->nIteration] & 1 ? 0x60 : 0x38;
    pLevelLinkData->pLevelCoord[pLevelLinkData->nIteration].nHeight = pLevelLinkData->nRand[0][pLevelLinkData->nIteration] & 1 ? 0x38 : 0x60;

    D2CoordStrc* pCoord = &pLevelLinkData->pLevelCoord[pLevelLinkData->nIteration];
    D2CoordStrc* pLinked = &pLevelLinkData->pLevelCoord[pLevelLinkData->pLink[pLevelLinkData->nIteration].nLevelLink];
    if (pLevelLinkData->nRand[2][pLevelLinkData->nIteration] == 1)
    {
        switch (pLevelLinkData->nRand[0][pLevelLinkData->nIteration])
        {
        case 0:
            pCoord->nX = pLinked->nX;
            pCoord->nY = pLinked->nY + pLinked->nHeight;
            pCoord->nX -= 16;
            break;
        case 1:
            pCoord->nX = pLinked->nX - pCoord->nWidth;
            pCoord->nY = pLinked->nY;
            pCoord->nY -= 16;
            break;
        case 2:
            pCoord->nX = pLinked->nX + pLinked->nWidth - pCoord->nWidth;
            pCoord->nY = pLinked->nY - pCoord->nHeight;
            pCoord->nX += 16;
            break;
        case 3:
            pCoord->nX = pLinked->nX + pLinked->nWidth;
            pCoord->nY = pLinked->nY + pLinked->nHeight - pCoord->nHeight;
            pCoord->nY += 16;
            break;
        }
    }
    else
    {
        switch (pLevelLinkData->nRand[0][pLevelLinkData->nIteration])
        {
        case 0:
            pCoord->nX = pLinked->nX + pLinked->nWidth - pCoord->nWidth;
            pCoord->nY = pLinked->nY + pLinked->nHeight;
            pCoord->nX += 16;
            break;
        case 1:
            pCoord->nX = pLinked->nX - pCoord->nWidth;
            pCoord->nY = pLinked->nY + pLinked->nHeight - pCoord->nHeight;
            pCoord->nY += 16;
            break;
        case 2:
            pCoord->nX = pLinked->nX;
            pCoord->nY = pLinked->nY - pCoord->nHeight;
            pCoord->nX -= 16;
            break;
        case 3:
            pCoord->nX = pLinked->nX + pLinked->nWidth;
            pCoord->nY = pLinked->nY;
            pCoord->nY -= 16;
            break;
        }
    }
    return 1;
}
