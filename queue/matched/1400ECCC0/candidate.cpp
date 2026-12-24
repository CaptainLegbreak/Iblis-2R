// SCMD_TriggerNearbyMonsterEffect
#include "D2Assert.h"
#include <cstring>

struct D2ActiveRoomStrc;

enum D2C_UnitTypes
{
    UNIT_PLAYER = 0,
    UNIT_MONSTER = 1,
    UNIT_OBJECT = 2,
    UNIT_MISSILE = 3,
    UNIT_ITEM = 4,
    UNIT_TILE = 5,
};

struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    D2CoordStrc tGameCoords;                // 0x10
};

struct D2MissileDataStrc
{
    char _unk0x00[0x30];
    int nData;                              // 0x30
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    char _unk0x0C[0x10 - 0x0C];
    D2MissileDataStrc* pMissileData;        // 0x10
    char _unk0x18[0x38 - 0x18];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char _unk0x40[0x128 - 0x40];
    unsigned int secondaryFlags;            // 0x128
};

struct D2MissileStrc
{
    unsigned int dwFlags;                   // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    D2UnitStrc* pOrigin;                    // 0x10
    D2UnitStrc* pTarget;                    // 0x18
    int nMissile;                           // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nTargetX;                           // 0x2C
    int nTargetY;                           // 0x30
    int nGfxArg;                            // 0x34
    int nVelocity;                          // 0x38
    int nSkill;                             // 0x3C
    int nSkillLevel;                        // 0x40
    int nLoops;                             // 0x44
    char _unk0x48[0x20];                    // 0x48
    int castId;                            // 0x68
    char _unk0x6C[0x04];                    // 0x6C
    int nInitFunc;                          // 0x70
    int nInitArg;                           // 0x74
    char _unk0x78[0x20];                    // 0x78
};

extern int g_PlayerIndex;   // 0x0000000141DD2314
D2UnitStrc* sub_000000014006B290(int nId);   // 0x000000014006B290
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
D2UnitStrc* sub_0000000140295C90(D2ActiveRoomStrc* pRoom, int nType, int nClassId);   // 0x0000000140295C90
D2UnitStrc* sub_0000000140110210(D2MissileStrc* pMissile, int nValue);   // 0x0000000140110210
// iblis: differs the same object, seen through the types this unit names

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline int PATH_GetXPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->wPosX;
}

inline int PATH_GetYPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->wPosY;
}

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetXPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetYPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

__forceinline D2UnitStrc* MISSILE_SubmitMissileRequest(D2UnitStrc* pUnit, int nMissile, int nX, int nY, int nSkill, int nSkillLevel)
{
    if (!pUnit)
    {
        return nullptr;
    }
    D2MissileStrc tMissile;
    memset(&tMissile, 0, sizeof(tMissile));
    tMissile.dwFlags = 1;
    tMissile.pOwner = pUnit;
    tMissile.nX = nX;
    tMissile.nY = nY;
    tMissile.nSkill = nSkill;
    tMissile.nSkillLevel = nSkillLevel;
    tMissile.castId = -1;
    tMissile.nMissile = nMissile;
    *reinterpret_cast<int*>(&tMissile._unk0x78[0]) = 0;
    return sub_0000000140110210(&tMissile, 0);
}

// Plays two missiles on the nearby monster 0x20E and marks it.
// After Iblis-Codex's SCMD_TriggerNearbyMonsterEffect (1.14d 0x0046B4A0).
// 0x00000001400ECCC0
void SCMD_TriggerNearbyMonsterEffect()
{
    D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer)
        return;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom)
        return;
    D2UnitStrc* pMonster = sub_0000000140295C90(pRoom, 1, 0x20E);
    if (!pMonster)
        return;

    const int nX = UNITS_GetXPosition(pMonster);
    const int nY = UNITS_GetYPosition(pMonster);
    MISSILE_SubmitMissileRequest(pPlayer, 0x25E, nX, nY, 0, 1);
    MISSILE_SubmitMissileRequest(pPlayer, 0x25B, nX, nY, 0, 1);
    pMonster->secondaryFlags |= 0x40000;
}
