#include <string.h>
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameActStrc
{
    char unk0x00[0x24];
    D2SeedStrc pSeed;                       // 0x24
};
struct D2GameStrc
{
    char unk0x0000[0x21D8];
    D2GameActStrc* pAct;                    // 0x21D8
    char unk0x21E0[0x50];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    D2CoordStrc tCoords;                    // 0x10
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x4];
    unsigned int dwUnitId;                  // 0x008
    char unk0x0C[0x2C];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0x118];
    D2UnitStrc* pListNext;                  // 0x158
};
struct D2SpawnEventStrc
{
    char unk0x00[0x2C];
    bool bPlayersTold;                      // 0x2C
    bool bField2D;                          // 0x2D
    char unk0x2E[0x2];
    int nMonsterGUID;                       // 0x30
};
extern const D2CoordStrc g_aPortalOffsets[8];   // 0x00000001419F9570

typedef int (*UnitCallback_140378CE0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_140378CE0 pfnCallback);   // 0x0000000140378CE0
int sub_0000000140440C00(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);   // 0x0000000140440C00
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_000000014036AF70(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, int nMask, D2ActiveRoomStrc** ppFreeRoom);   // 0x000000014036AF70
void* AllocUnit(int n1, int n2, int n3, int n4, void* pGame, void* p6, short n7, int n8, int n9, void* p10);   // 0x00000001403767C0

// The solved body of the called function: it leaves the unit's id in its register.
// 0x0000000140377260
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitGUID)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppUnitList = sub_0000000140377260(nUnitType, pGame, nUnitGUID);
    if (ppUnitList)
    {
        for (D2UnitStrc* pUnit = *(sub_0000000140377260(nUnitType, pGame, nUnitGUID)); pUnit; pUnit = pUnit->pListNext)
        {
            if (pUnit->dwUnitId == nUnitGUID)
                return pUnit;
        }
    }
    return nullptr;
}

inline D2SeedStrc* GAME_GetSeed(D2GameStrc* pGame)
{
    D2_ASSERT(pGame->pAct);
    return &pGame->pAct->pSeed;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + pSeed->nLowSeed * 0x6AC690C5ull;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

inline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoords)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        *pCoords = pUnit->pStaticPath->tCoords;
        break;
    default:
        if (pUnit->pDynamicPath)
        {
            pCoords->nX = pUnit->pDynamicPath->wPosX;
            pCoords->nY = pUnit->pDynamicPath->wPosY;
        }
        else
        {
            pCoords->nX = 0;
            pCoords->nY = 0;
        }
        break;
    }
}

// Opens portals on every other point around the event's monster, after telling the players once.
// 0x0000000140440E00
bool sub_0000000140440E00(D2GameStrc* pGame, D2SpawnEventStrc* pEvent)
{
    if (!pEvent->bPlayersTold)
    {
        SUNIT_IterateUnitsOfType(pGame, 0, nullptr, sub_0000000140440C00);
        pEvent->bPlayersTold = true;
        pEvent->bField2D = false;
        D2UnitStrc* pMonster = SUNIT_GetServerUnit(pGame, 1, pEvent->nMonsterGUID);
        if (pMonster)
        {
            int nIndex = SEED_RollRandomNumber(GAME_GetSeed(pGame)) & 1;
            D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pMonster);
            D2CoordStrc tCenter;
            UNITS_GetCoords(pMonster, &tCenter);
            for (; nIndex < sizeof(g_aPortalOffsets) / sizeof(g_aPortalOffsets[0]); ++nIndex)
            {
                D2CoordStrc tCoords = tCenter;
                tCoords.nX += g_aPortalOffsets[nIndex].nX;
                tCoords.nY += g_aPortalOffsets[nIndex].nY;
                D2ActiveRoomStrc* pFreeRoom;
                sub_000000014036AF70(pGame, pRoom, &tCoords, 3, 0x3F11, &pFreeRoom);
                if (pFreeRoom)
                    AllocUnit(2, 131, tCoords.nX, tCoords.nY, pGame, pFreeRoom, 1, 0, 0, nullptr);
            }
        }
    }
    return true;
}
