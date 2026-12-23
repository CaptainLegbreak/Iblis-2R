extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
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
    unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}

// Iblis-Codex's DRLGOUTPLACE_PlaceLinkedCoordCentered (OutPlace.cpp), inlined.
inline void DRLGOUTPLACE_PlaceLinkedCoordCentered(D2CoordStrc* pDrlgCoord1, D2CoordStrc* pDrlgCoord2, int nDirection, int nOffsetMode)
{
    switch (nDirection)
    {
    case 0:
        pDrlgCoord2->nX = pDrlgCoord1->nX;
        pDrlgCoord2->nY = pDrlgCoord1->nY + pDrlgCoord1->nHeight;
        if (nOffsetMode == 1)
        {
            pDrlgCoord2->nX -= pDrlgCoord2->nWidth / 2 + 8;
        }
        break;
    case 1:
        pDrlgCoord2->nX = pDrlgCoord1->nX;
        pDrlgCoord2->nY = pDrlgCoord1->nY + pDrlgCoord1->nHeight;
        if (nOffsetMode == 1)
        {
            pDrlgCoord2->nX += pDrlgCoord2->nWidth / 2 + 8;
        }
        break;
    case 2:
        pDrlgCoord2->nX = pDrlgCoord1->nX - pDrlgCoord2->nWidth;
        pDrlgCoord2->nY = pDrlgCoord1->nY;
        if (nOffsetMode == 1)
        {
            pDrlgCoord2->nY -= pDrlgCoord2->nHeight / 2 + 8;
        }
        break;
    case 3:
        pDrlgCoord2->nX = pDrlgCoord1->nX - pDrlgCoord2->nWidth;
        pDrlgCoord2->nY = pDrlgCoord1->nY;
        if (nOffsetMode == 1)
        {
            pDrlgCoord2->nY += pDrlgCoord2->nHeight / 2 + 8;
        }
        break;
    case 4:
        pDrlgCoord2->nX = pDrlgCoord1->nX;
        pDrlgCoord2->nY = pDrlgCoord1->nY - pDrlgCoord2->nHeight;
        if (nOffsetMode == 1)
        {
            pDrlgCoord2->nX -= pDrlgCoord2->nWidth / 2 + 8;
        }
        break;
    case 5:
        pDrlgCoord2->nX = pDrlgCoord1->nX;
        pDrlgCoord2->nY = pDrlgCoord1->nY - pDrlgCoord2->nHeight;
        if (nOffsetMode == 1)
        {
            pDrlgCoord2->nX += pDrlgCoord2->nWidth / 2 + 8;
        }
        break;
    case 6:
        pDrlgCoord2->nX = pDrlgCoord1->nX + pDrlgCoord1->nWidth;
        pDrlgCoord2->nY = pDrlgCoord1->nY;
        if (nOffsetMode == 1)
        {
            pDrlgCoord2->nY -= pDrlgCoord2->nHeight / 2 + 8;
        }
        break;
    case 7:
        pDrlgCoord2->nX = pDrlgCoord1->nX + pDrlgCoord1->nWidth;
        pDrlgCoord2->nY = pDrlgCoord1->nY;
        if (nOffsetMode == 1)
        {
            pDrlgCoord2->nY += pDrlgCoord2->nHeight / 2 + 8;
        }
        break;
    default:
        return;
    }
}

// Iblis-Codex's DRLGOUTPLACE_TryNextCenteredSideOffset (1.14d 0x00676280, Source/D2Common/DRLG/OutPlace.cpp).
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
        int nRand = (pLevelLinkData->nRand[0][nIteration] + 1) % 8;
        if (nRand == pLevelLinkData->nRand[1][nIteration])
        {
            return 0;
        }

        // non-original: compiler barrier, keeps the original order of the statements around it (as in 0x1402F6090)
        _ReadWriteBarrier();
        pLevelLinkData->nRand[0][nIteration] = nRand;
    }

    DRLGOUTPLACE_PlaceLinkedCoordCentered(&pLevelLinkData->pLevelCoord[pLevelLinkData->pLink[pLevelLinkData->nIteration].nLevelLink], &pLevelLinkData->pLevelCoord[pLevelLinkData->nIteration], pLevelLinkData->nRand[0][pLevelLinkData->nIteration], 1);

    return 1;
}
