#include "D2Assert.h"
// Picks a target player for a unit: of the game's eight client slots, the last player on the unit's level who is
// alive and active, within range (distance below 1020) and wins a d20 roll weighted by character class.
struct D2ActiveRoomStrc;
struct D2LevelStrc_1404A2E60 { char pad[0x1F8]; int nLevelId; };
struct D2DrlgRoomStrc_1404A2E60 { char pad[0x90]; D2LevelStrc_1404A2E60* pLevel; };
struct D2ActiveRoomStrc { char pad[0x18]; D2DrlgRoomStrc_1404A2E60* pDrlgRoom; };

struct D2DynamicPathStrc_1404A2E60
{
    char pad00[2];
    unsigned short wPosX;   // 0x02
    char pad04[2];
    unsigned short wPosY;   // 0x06
    char pad08[8];
    int nStaticX;   // 0x10
    int nStaticY;   // 0x14
    char pad18[8];
    D2ActiveRoomStrc* pRoom;   // 0x20
};

struct D2UnitStrc
{
    int dwUnitType;   // 0x00
    unsigned int dwClassId;   // 0x04
    int dwUnitId;   // 0x08
    int dwAnimMode;   // 0x0C
    char pad10[0x28 - 0x10];
    unsigned int nSeedLow;   // 0x28
    unsigned int nSeedHigh;   // 0x2C
    char pad30[8];
    D2DynamicPathStrc_1404A2E60* pPath;   // 0x38
    char pad40[0x124 - 0x40];
    unsigned int dwFlags;   // 0x124
    unsigned int dwFlagEx;   // 0x128
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
int sub_0000000140413360(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140413360

struct D2ClientSlot_1404A2E60 { D2UnitStrc* pPlayer; };
struct D2GameStrc_1404A2E60
{
    char pad[0x21E0];
    D2ClientSlot_1404A2E60* aSlots[8];   // 0x21E0
};

static __forceinline int GetLevelId_1404A2E60(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->pDrlgRoom->pLevel->nLevelId;
}

static __forceinline D2ActiveRoomStrc* GetRoom_1404A2E60(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return *(D2ActiveRoomStrc**)pUnit->pPath;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->pRoom;
        return 0;
    }
}

static __forceinline unsigned int Roll_1404A2E60(D2UnitStrc* pUnit)
{
    unsigned long long nValue = (unsigned long long)pUnit->nSeedLow * 0x6AC690C5 + pUnit->nSeedHigh;
    pUnit->nSeedLow = (unsigned int)nValue;
    pUnit->nSeedHigh = (unsigned int)(nValue >> 32);
    return (unsigned int)nValue;
}

// 0x00000001404A2E60
D2UnitStrc* sub_00000001404A2E60(D2GameStrc_1404A2E60* pGame, D2UnitStrc* pUnit)
{
    D2ClientSlot_1404A2E60** ppSlot = pGame->aSlots;
    D2UnitStrc* pTarget = 0;
    D2ClientSlot_1404A2E60* pSlot = *ppSlot;
    int nX, nY;
    D2DynamicPathStrc_1404A2E60* pPath;
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        pPath = pUnit->pPath;
        nX = pPath->nStaticX;
        break;
    default:
        pPath = pUnit->pPath;
        nX = pPath ? pPath->wPosX : 0;
        break;
    }
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        nY = pPath->nStaticY;
        break;
    default:
        nY = pPath ? pPath->wPosY : 0;
        break;
    }
    int nLevelId = GetLevelId_1404A2E60(UNITS_GetRoom(pUnit));
    for (int i = 0; i < 8; ++i)
    {
        if (pSlot)
        {
            D2UnitStrc* pPlayer = pSlot->pPlayer;
            if (GetLevelId_1404A2E60(GetRoom_1404A2E60(pPlayer)) == nLevelId && !(pPlayer->dwFlags & 0x10000))
            {
                switch (pPlayer->dwUnitType)
                {
                case 0:
                    if (!pPlayer->dwAnimMode || pPlayer->dwAnimMode == 0x11)
                        goto lNext;
                    break;
                case 1:
                    if (!pPlayer->dwAnimMode || pPlayer->dwAnimMode == 0xC)
                        goto lNext;
                    break;
                default:
                    if (pPlayer->dwFlagEx & 0x4000000)
                        goto lNext;
                    break;
                }
                if ((unsigned int)sub_0000000140413360(pPlayer, nX, nY) < 1020)
                {
                    D2_ASSERT(pPlayer->dwUnitType == 0);
                    int aWeights[8] = { 35, 40, 30, 15, 0, 20, 10, 25 };
                    int nWeight = aWeights[pPlayer->dwClassId];
                    int nScore = (int)(Roll_1404A2E60(pUnit) % 20) + nWeight;
                    if (nScore >= 0)
                        pTarget = pPlayer;
                }
            }
        }
    lNext:
        pSlot = *++ppSlot;
    }
    return pTarget;
}
