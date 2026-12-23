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

// Puts a level at one of the eight places around the one it links to, on the next of them each time; the first is
// rolled. 0 once every place has been tried.
// 0x00000001402F61F0
int sub_00000001402F61F0(void* pUnused, D2DrlgLevelLinkDataStrc* pLevelLinkData)
{
    int nIteration = pLevelLinkData->nIteration;
    if (pLevelLinkData->nRand[1][nIteration] == -1)
    {
        pLevelLinkData->nRand[1][nIteration] = SEED_RollRandomNumber(&pLevelLinkData->pSeed) & 7;
        pLevelLinkData->nRand[0][pLevelLinkData->nIteration] = pLevelLinkData->nRand[1][pLevelLinkData->nIteration];
    }
    else
    {
        const int nNext = (pLevelLinkData->nRand[0][nIteration] + 1) % 8;
        if (nNext != pLevelLinkData->nRand[1][nIteration])
            pLevelLinkData->nRand[0][nIteration] = nNext;
        else
            return 0;
    }

    D2CoordStrc* pCoord = &pLevelLinkData->pLevelCoord[pLevelLinkData->nIteration];
    D2CoordStrc* pLinked = &pLevelLinkData->pLevelCoord[pLevelLinkData->pLink[pLevelLinkData->nIteration].nLevelLink];
    switch (pLevelLinkData->nRand[0][pLevelLinkData->nIteration])
    {
    case 0:
        pCoord->nX = pLinked->nX;
        pCoord->nY = pLinked->nY + pLinked->nHeight;
        pCoord->nX = pCoord->nX - pCoord->nWidth / 2 - 8;
        break;
    case 1:
        pCoord->nX = pLinked->nX;
        pCoord->nY = pLinked->nY + pLinked->nHeight;
        pCoord->nX = pCoord->nX + pCoord->nWidth / 2 + 8;
        break;
    case 2:
        pCoord->nX = pLinked->nX - pCoord->nWidth;
        pCoord->nY = pLinked->nY;
        pCoord->nY = pCoord->nY - pCoord->nHeight / 2 - 8;
        break;
    case 3:
        pCoord->nX = pLinked->nX - pCoord->nWidth;
        pCoord->nY = pLinked->nY;
        pCoord->nY = pCoord->nY + pCoord->nHeight / 2 + 8;
        break;
    case 4:
        pCoord->nX = pLinked->nX;
        pCoord->nY = pLinked->nY - pCoord->nHeight;
        pCoord->nX = pCoord->nX - pCoord->nWidth / 2 - 8;
        break;
    case 5:
        pCoord->nX = pLinked->nX;
        pCoord->nY = pLinked->nY - pCoord->nHeight;
        pCoord->nX = pCoord->nX + pCoord->nWidth / 2 + 8;
        break;
    case 6:
        pCoord->nX = pLinked->nX + pLinked->nWidth;
        pCoord->nY = pLinked->nY;
        pCoord->nY = pCoord->nY - pCoord->nHeight / 2 - 8;
        break;
    case 7:
        pCoord->nX = pLinked->nX + pLinked->nWidth;
        pCoord->nY = pLinked->nY;
        pCoord->nY = pCoord->nY + pCoord->nHeight / 2 + 8;
        break;
    }
    return 1;
}
