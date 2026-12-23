#include "D2Assert.h"
typedef unsigned char uint8_t;

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2RoomStrc;
struct D2DrlgRoomStrc
{
    char unk0x00[0x48];
    D2DrlgRoomStrc* pDrlgRoomNext;          // 0x48
    unsigned int dwFlags;                   // 0x50
    char unk0x54[0x4];
    D2RoomStrc* pRoom;                      // 0x58
    int nTileXPos;                          // 0x60
    int nTileYPos;                          // 0x64
    int nTileWidth;                         // 0x68
    int nTileHeight;                        // 0x6C
    char unk0x70[0x4];
    int nType;                              // 0x74
};
struct Owner_1402E6240;
struct D2DrlgLevelStrc
{
    char unk0x000[0x8];
    int nRooms;                             // 0x008
    char unk0x00C[0x4];
    D2DrlgRoomStrc* pFirstRoomEx;           // 0x010
    char unk0x018[0xC];
    int nPosX;                              // 0x024
    int nPosY;                              // 0x028
    int nWidth;                             // 0x02C
    int nHeight;                            // 0x030
    char unk0x034[0x1B8 - 0x34];
    D2DrlgLevelStrc* pNextLevel;            // 0x1B8
    char unk0x1C0[0x8];
    Owner_1402E6240* pDrlg;                 // 0x1C8
    char unk0x1D0[0x14];
    D2SeedStrc pSeed;                       // 0x1E4
    char unk0x1EC[0xC];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgStrc
{
    char unk0x000[0x868];
    D2DrlgLevelStrc* pLevel;                // 0x868
};
struct Record1402A06A0
{
    char unk0x00[0x90];
    int nField90;                           // 0x90
};
struct Data_1402E6240
{
    int n0;
};

Record1402A06A0* sub_00000001402A06A0(unsigned char nSlot, int nId);   // 0x00000001402A06A0
D2DrlgLevelStrc* sub_0000000140258560(uint8_t nVersion, D2DrlgStrc* pDrlg, int nLevelId);   // 0x0000000140258560
void sub_0000000140258FD0(unsigned char v, D2DrlgLevelStrc* l);   // 0x0000000140258FD0
D2DrlgRoomStrc* sub_00000001402E5DD0(uint8_t nVersion, D2DrlgLevelStrc* pLevel, int* pX, int* pY);   // 0x00000001402E5DD0
D2DrlgRoomStrc* sub_00000001402E5C60(uint8_t nVersion, D2DrlgLevelStrc* pLevel, int nTileIndex, int* pX, int* pY);   // 0x00000001402E5C60
Data_1402E6240* sub_00000001402E6240(uint8_t nVersion, Owner_1402E6240* pOwner, int nId);   // 0x00000001402E6240
// iblis: differs its first argument is the data-table version byte it passes on to 0x1402A06A0 (nSlot there)
void DRLGROOMTILE_LoadDT1FilesForRoom(uint8_t nVersion, D2DrlgRoomStrc* pDrlgRoom);   // 0x00000001402FBA60
void sub_00000001402E9700(unsigned char nAct, D2DrlgRoomStrc* pRoomEx);   // 0x00000001402E9700
void DRLGACTIVATE_CreateRoom(unsigned char v, D2DrlgRoomStrc* r);   // 0x00000001402C8F10

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ULL * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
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

// Finds the room of a level to place a unit in: at a warp tile when the level's definition asks for one, otherwise
// at the level's own spawn place, a room with a warp, the room at the level's centre or a random room. Builds the
// level and readies the room on the way, and gives the place in *pX, *pY.
// 0x00000001402E5F60
D2RoomStrc* sub_00000001402E5F60(uint8_t nVersion, D2DrlgStrc* pDrlg, int nLevelId, int nTileIndex, int* pX, int* pY)
{
    Record1402A06A0* pLevelDef = sub_00000001402A06A0(nVersion, nLevelId);
    *pX = -1;
    *pY = -1;

    D2DrlgLevelStrc* pLevel = pDrlg->pLevel;
    for (; pLevel; pLevel = pLevel->pNextLevel)
    {
        if (pLevel->nLevelId == nLevelId)
            break;
    }
    if (!pLevel)
        pLevel = sub_0000000140258560(nVersion, pDrlg, nLevelId);

    if (!pLevel->pFirstRoomEx)
        sub_0000000140258FD0(nVersion, pLevel);

    D2DrlgRoomStrc* pRoomEx;
    if (pLevelDef->nField90)
    {
        if (nTileIndex == 13)
            pRoomEx = sub_00000001402E5DD0(nVersion, pLevel, pX, pY);
        else
            pRoomEx = sub_00000001402E5C60(nVersion, pLevel, nTileIndex, pX, pY);
    }
    else
    {
        pRoomEx = sub_00000001402E5DD0(nVersion, pLevel, pX, pY);
        if (!pRoomEx)
        {
            for (pRoomEx = pLevel->pFirstRoomEx; pRoomEx; pRoomEx = pRoomEx->pDrlgRoomNext)
            {
                if (pRoomEx->dwFlags & 0xFF0)
                {
                    uint8_t nWarp = 0;
                    for (unsigned int nFlag = 0x10; nFlag & 0xFF0; nFlag *= 2, ++nWarp)
                    {
                        if ((pRoomEx->dwFlags & nFlag) && sub_00000001402E6240(nVersion, pLevel->pDrlg, pLevel->nLevelId)[nWarp].n0 != -1)
                            goto found;
                    }
                }
            }

            D2DrlgRoomStrc* pFirst = pLevel->pFirstRoomEx;
            const int nX = pLevel->nPosX + pLevel->nWidth / 2 - 2;
            const int nY = pLevel->nPosY - 2 + pLevel->nHeight / 2;
            for (pRoomEx = pFirst; pRoomEx; pRoomEx = pRoomEx->pDrlgRoomNext)
            {
                if (nX >= pRoomEx->nTileXPos && nY >= pRoomEx->nTileYPos && nX < pRoomEx->nTileXPos + pRoomEx->nTileWidth && nY < pRoomEx->nTileYPos + pRoomEx->nTileHeight)
                    break;
            }
            if (!pRoomEx)
            {
                D2_ASSERT(pFirst);
                int nRand = SEED_RollLimitedRandomNumber(&pLevel->pSeed, pLevel->nRooms);
                pRoomEx = pLevel->pFirstRoomEx;
                for (; nRand; --nRand)
                    pRoomEx = pRoomEx->pDrlgRoomNext;
            }
        }
found:
        if (!pRoomEx)
            return nullptr;
        if (*pX == -1 || *pY == -1)
        {
            *pX = pRoomEx->nTileXPos + pRoomEx->nTileWidth / 2;
            *pY = pRoomEx->nTileYPos + pRoomEx->nTileHeight / 2;
        }
    }

    if (!(pRoomEx->dwFlags & 0x1000000))
        DRLGROOMTILE_LoadDT1FilesForRoom(nVersion, pRoomEx);
    if (!(pRoomEx->dwFlags & 0x2000000) && pRoomEx->nType == 2)
        sub_00000001402E9700(nVersion, pRoomEx);
    if (!(pRoomEx->dwFlags & 0x100000))
        DRLGACTIVATE_CreateRoom(nVersion, pRoomEx);
    return pRoomEx->pRoom;
}
