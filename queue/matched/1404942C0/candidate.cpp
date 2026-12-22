// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char unk0x00[0x2];
    unsigned short wPosX;                   // 0x02
    char unk0x04[0x2];
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};

struct D2UnitStaticPathStrc
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2DrlgLevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x50];
    unsigned int dwFlags;                   // 0x50
    char unk0x54[0x3C];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
struct D2UnitStrc;
struct D2MissileDataStrc
{
    char unk0x00[0x30];
    int nTargetGUID;                        // 0x30
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2MissileDataStrc* pMissileData;        // 0x010
    char unk0x18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2UnitStaticPathStrc* pStaticPath;
    };                                      // 0x038
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int frame;                              // 0x170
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
    int nGfx;                               // 0x34
    int nVelocity;                          // 0x38
    int nSkill;                             // 0x3C
    int nSkillLevel;                        // 0x40
    char unk0x44[0x24];
    int castId;                             // 0x68
    char unk0x6C[0x4];
    int nInitFunc;                          // 0x70
    int nInitArg;                           // 0x74
    char unk0x78[0x20];
};
D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pMissileParams);   // 0x0000000140407790
struct D2TxtRecord_000000014029C050
{
    char unk0x00[0x98];
    int dwFrameCnt[8];                      // 0x98
};
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char nVersion, unsigned int nClassId);   // 0x000000014029C050
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014027F320
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x0000000140336310
D2UnitStrc* sub_00000001402DFB00(D2ActiveRoomStrc* pRoom, int nUnitType, int nClassId);   // 0x00000001402DFB00

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

inline int* MISSILE_GetTargetGUID(D2UnitStrc* pMissile)
{
    if (pMissile->dwUnitType == 3 && pMissile->pMissileData)
        return &pMissile->pMissileData->nTargetGUID;
    return nullptr;
}

inline void MISSILE_SetTargetGUID(D2UnitStrc* pMissile, int nTargetGUID)
{
    if (int* pTargetGUID = MISSILE_GetTargetGUID(pMissile))
        *pTargetGUID = nTargetGUID;
}

inline void DUNGEON_SetHasPortalFlag(D2ActiveRoomStrc* pRoom)
{
    if (pRoom)
        pRoom->data->dwFlags |= 0x400000;
}

// Sends the orb mist from the unit to the Compelling Orb's stairs; when the missile cannot be made, the stairs open
// at once.
// 0x00000001404942C0
void QUESTSFX_SpawnCompellingOrbMissile(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2UnitStrc* hStairs = sub_00000001402DFB00(UNITS_GetRoom(pUnit), 2, 386);
    D2_ASSERT(hStairs);
    D2MissileStrc tParams = {};
    tParams.dwFlags = 0x420;
    tParams.nMissile = 368;
    tParams.pOwner = pUnit;
    tParams.pOrigin = pUnit;
    tParams.nTargetX = UNITS_GetXPosition(hStairs);
    tParams.nTargetY = UNITS_GetYPosition(hStairs);
    tParams.nSkillLevel = 1;
    tParams.castId = -1;
    D2UnitStrc* pMissile = Create(pGame, &tParams);
    if (pMissile)
    {
        MISSILE_SetTargetGUID(pMissile, hStairs->id);
        DUNGEON_SetHasPortalFlag(UNITS_GetRoom(hStairs));
    }
    else if (hStairs->mode == 0)
    {
        UNITS_ChangeAnimMode(hStairs, 1);
        Event(pGame, hStairs, 1, pGame->frame + (static_cast<unsigned int>(sub_000000014029C050(pGame->nItemsTxtVersion, 386)->dwFrameCnt[1]) >> 8), nullptr, 0, 0, 0);
    }
}
