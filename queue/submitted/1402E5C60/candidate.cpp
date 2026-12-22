typedef unsigned char uint8_t;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2DrlgStrc;
struct D2DrlgRoomStrc;
struct TileInfo_1402E5C60
{
    int nPosX;                              // 0x00
    int nPosY;                              // 0x04
    int nTileIndex;                         // 0x08
};
struct D2DrlgLevelStrc
{
    char unk0x000[0x34];
    TileInfo_1402E5C60 pTileInfo[32];       // 0x034
    char unk0x1B4[0x14];
    D2DrlgStrc* pLevel1C8;                  // 0x1C8
    char unk0x1D0[0x14];
    D2SeedStrc pSeed;                       // 0x1E4
    char unk0x1EC[0x14];
    int nTileInfo;                          // 0x200
};
struct Coord_1402E5C60
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
extern const Coord_1402E5C60 g_000000014172EB20[];   // 0x000000014172EB20

D2DrlgRoomStrc* sub_0000000140259190(uint8_t nVersion, int nX, int nY, D2DrlgStrc* pDrlg, D2DrlgRoomStrc* pHint, D2DrlgLevelStrc* pLevel);   // 0x0000000140259190

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ULL * pSeed->nLowSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}
inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if (nMax & (nMax - 1))
        return SEED_RollRandomNumber(pSeed) % nMax;
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

// Picks at random one of the level's warp tiles of a kind, or of the same pair, and returns its place and room.
// 0x00000001402E5C60
D2DrlgRoomStrc* sub_00000001402E5C60(uint8_t nVersion, D2DrlgLevelStrc* pLevel, int nTileIndex, int* pX, int* pY)
{
    const Coord_1402E5C60& tWarp = g_000000014172EB20[nTileIndex];
    int nMatches = 0;
    int nRand = 0;
    const int nTiles = pLevel->nTileInfo;
    for (int i = 0; i < nTiles; ++i)
    {
        if (nTileIndex == pLevel->pTileInfo[i].nTileIndex || tWarp.nX && tWarp.nY == g_000000014172EB20[pLevel->pTileInfo[i].nTileIndex].nY)
            ++nMatches;
    }
    if (nMatches)
        nRand = SEED_RollLimitedRandomNumber(&pLevel->pSeed, nMatches) + 1;
    else
        nRand = 0;

    int i;
    const int nTiles2 = pLevel->nTileInfo;
    for (i = 0; i < nTiles2; ++i)
    {
        if (nTileIndex == pLevel->pTileInfo[i].nTileIndex || tWarp.nX && tWarp.nY == g_000000014172EB20[pLevel->pTileInfo[i].nTileIndex].nY)
            --nRand;
        if (nRand <= 0)
            break;
    }
    const int nX = pLevel->pTileInfo[i].nPosX;
    const int nY = pLevel->pTileInfo[i].nPosY;
    D2DrlgStrc* const pDrlg = pLevel->pLevel1C8;
    *pX = nX;
    *pY = nY;
    return sub_0000000140259190(nVersion, nX, nY, pDrlg, nullptr, pLevel);
}
