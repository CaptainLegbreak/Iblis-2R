// 0x000000014050E7F0  Source/D2Game/Objects/Objects.cpp
// Adapted from Iblis-Codex's OBJECTS_InitFunction28_GoldPlaceHolder (1.14d, Source/D2Game/Objects/Objects.cpp).

#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc;
struct D2ActiveRoomStrc;

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

struct D2SeedStrc
{
    unsigned int nLowSeed;
    unsigned int nHighSeed;
};

struct D2ObjInitFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* pObject;                             // +0x08
    D2ActiveRoomStrc* pRoom;                         // +0x10
    D2SeedStrc* pSeed;                               // +0x18
    char _unk0x20[0x8];
    int nX;                                          // +0x28
    int nY;                                          // +0x2C
};

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax);   // 0x0000000140153B00
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
unsigned short COLLISION_CheckMaskWithSizeXY(D2ActiveRoomStrc* pRoom, int nX, int nY, int nSizeX, int nSizeY, int nMask);   // 0x0000000140364B20
D2UnitStrc* ITEMS_DropGoldAtCoordinates(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoords);   // 0x000000014043F6F0

static __forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long nSeed = pSeed->nHighSeed + 0x6ac690c5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}

// 0x000000014050E7F0
void OBJECTS_InitFunction28_GoldPlaceHolder(D2ObjInitFnStrc* pOp)
{
    if (UNITS_GetUnitMode(pOp->pObject) != 0)
    {
        return;
    }

    UNITS_ChangeAnimMode(pOp->pObject, 2);
    D2CoordStrc pCoord;
    pCoord.nX = pOp->nX;
    pCoord.nY = pOp->nY;

    const int nCounter = SEED_RollLimitedRandomNumber(pOp->pSeed, 9) + 1;
    for (int i = 0; i < nCounter; ++i)
    {
        const int nOffsetX = SEED_RollRandomNumber(pOp->pSeed) & 3;
        const int nOffsetY = SEED_RollRandomNumber(pOp->pSeed) & 3;
        D2ActiveRoomStrc* pRoom = COLLISION_GetRoomBySubTileCoordinates(pOp->pRoom, pCoord.nX + nOffsetX, pCoord.nY + nOffsetY);
        if (pRoom == pOp->pRoom)
        {
            pCoord.nX = pOp->nX + nOffsetX;
            pCoord.nY = pOp->nY + nOffsetY;
            if (!COLLISION_CheckMaskWithSizeXY(pRoom, pCoord.nX, pCoord.nY, 1, 1, 0x3F11))
            {
                ITEMS_DropGoldAtCoordinates(pOp->pGame, pOp->pRoom, &pCoord);
            }
        }
    }
}
