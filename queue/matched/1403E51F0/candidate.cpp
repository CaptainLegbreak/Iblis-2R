struct Coords_1403E51F0
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
    int nTileX;                             // 0x10
    int nTileY;                             // 0x14
    int nTileWidth;                         // 0x18
    int nTileHeight;                        // 0x1C
};
struct ObjectsTxt_1403E51F0
{
    char pad00[0x06];
    unsigned char nFlags;                   // 0x06
};
struct Spot_1403E51F0
{
    char pad00[0x08];
    int nX;                                 // 0x08, in tiles, from the room's corner
    int nY;                                 // 0x0C
    char pad10[0x10];
    ObjectsTxt_1403E51F0* pInfo;            // 0x20
    char pad28[0x20];
};
struct Spots_1403E51F0
{
    char pad00[0x20];
    Spot_1403E51F0* pSpots;                 // 0x20
    int nSpots;                             // 0x28
};
struct Room_140263330
{
    void* p00;
    Spots_1403E51F0* pSpots;                // 0x08
    char pad10[0x70];
    Coords_1403E51F0 tCoords;               // 0x80
    unsigned int nSeed;                     // 0xA0
    unsigned int nSeedHigh;                 // 0xA4
};
unsigned short sub_0000000140263330(Room_140263330* pRoom, int nX, int nY, int nMask);   // 0x0000000140263330
unsigned short COLLISION_CheckCollisionMaskWithAdjacentCells(Room_140263330* pRoom, int nX, int nY, int nMask);   // 0x0000000140263A70
struct Offset_1403E51F0
{
    int nX;
    int nY;
};
extern const Offset_1403E51F0 g_0000000141647380[4];   // 0x0000000141647380

struct D2SeedStrc
{
    unsigned int nLowSeed;
    unsigned int nHighSeed;
};
union D2SeedValue
{
    unsigned long long lSeed;
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
};
__forceinline unsigned int RollRandomNumber(D2SeedStrc* pSeed)
{
    D2SeedValue tSeed;
    tSeed.lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = tSeed.nHighSeed;
    pSeed->nLowSeed = tSeed.nLowSeed;
    return pSeed->nLowSeed;
}
__forceinline unsigned int RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return RollRandomNumber(pSeed) % (unsigned int)nMax;
    return RollRandomNumber(pSeed) & (nMax - 1);
}
inline D2SeedStrc* GetSeed(Room_140263330* pRoom) { return reinterpret_cast<D2SeedStrc*>(&pRoom->nSeed); }
inline void GetCoords(const Room_140263330* pRoom, Coords_1403E51F0* pCoords)
{
    *pCoords = pRoom->tCoords;
}
inline Coords_1403E51F0 GetCoordsOf(const Room_140263330* pRoom)
{
    Coords_1403E51F0 t;
    GetCoords(pRoom, &t);
    return t;
}
inline bool GetCoordsIf(const Room_140263330* pRoom, Coords_1403E51F0* pCoords)
{
    if (!pRoom)
        return false;
    *pCoords = pRoom->tCoords;
    return true;
}

// Finds a free place at one of the room's marked spots, starting from a random one: the middle of the spot's tile
// must be free of 0x100, and one of the four places around it free of what stops a unit.
// 0x00000001403E51F0
int sub_00000001403E51F0(void* pGame, Room_140263330* pRoom, int* pX, int* pY)
{
    if (!pRoom || !pRoom->pSpots)
        return 0;
    Spot_1403E51F0* const pSpots = pRoom->pSpots->pSpots;
    const int nSpots = pRoom->pSpots->nSpots;
    if (!pSpots || !nSpots)
        return 0;
    int nFirst = RollLimitedRandomNumber(GetSeed(pRoom), nSpots);
    Coords_1403E51F0 tCoords;
    if (!GetCoordsIf(pRoom, &tCoords))
        return 0;

    int nSpot = nFirst ? nFirst : 1;
    const int nLast = nSpot - 1;
    while (nSpot != nLast)
    {
        const Spot_1403E51F0* const pSpot = &pSpots[nSpot];
        if (pSpot->pInfo && pSpot->pInfo->nFlags & 2)
        {
            const int nX = (tCoords.nTileX + pSpot->nX) * 5 + 3;
            const int nY = (tCoords.nTileY + pSpot->nY) * 5 + 3;
            if (!sub_0000000140263330(pRoom, nX, nY, 0x100))
            {
                for (int i = 0; i < 4; ++i)
                {
                    if (!COLLISION_CheckCollisionMaskWithAdjacentCells(pRoom, nX + g_0000000141647380[i].nX, nY + g_0000000141647380[i].nY, 0x1C09))
                    {
                        *pX = nX;
                        *pY = nY;
                        return 1;
                    }
                }
            }
        }
        nSpot = (unsigned int)(nSpot + 1) % (unsigned int)nSpots;
    }
    return 0;
}
