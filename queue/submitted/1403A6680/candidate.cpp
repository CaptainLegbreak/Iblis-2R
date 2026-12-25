#include "D2Assert.h"
#include <new>
#include <cstring>
#include <algorithm>

struct D2UnitStrc;
struct D2LevelRecordStrc { char pad00[0x1F8]; int nLevelId; };
struct D2DrlgRoomStrc { char pad00[0x90]; D2LevelRecordStrc* pLevel; };
struct D2ActiveRoomStrc { char pad00[0x18]; D2DrlgRoomStrc* pDrlgRoom; };
struct Point { int x, y; };
struct D2GameStrc { char pad00[0x106]; unsigned char nVersion; };
struct D2MissileDataStrc { char pad00[0xC]; short nSkillId, nSkillLevel; };
struct D2DynamicPathStrc { unsigned short wOffsetX, wPosX, wOffsetY, wPosY; char pad08[0x18]; D2ActiveRoomStrc* pRoom; };
struct D2StaticPathStrc { D2ActiveRoomStrc* pRoom; char pad08[8]; int dwPosX; int dwPosY; };
struct D2UnitStrc
{
    int dwUnitType, dwClassId;
    unsigned int dwUnitId;
    int nMode;
    D2MissileDataStrc* pMissileData;
    char pad18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;
    };
    char pad40[0xA8];
    int nOwnerType, nOwnerId;
    char padF0[0x38];
    unsigned int secondaryFlags;
    int dwOwnerGUID;
};
struct D2MissileStrc
{
    unsigned int dwFlags;
    D2UnitStrc* pOwner;
    D2UnitStrc* pOrigin;
    D2UnitStrc* pTarget;
    int nMissile;
    int nX;
    int nY;
    int nTargetX;
    int nTargetY;
    int nGfxArg;
    int nVelocity;
    int nSkill;
    int nSkillLevel;
    int nLoops;                 // 0x44
    char pad48[0x14];
    int nRange;                // 0x5C
    char pad60[8];
    int castId;                 // 0x68
    char pad6C[4];
    int nInitFunc;              // 0x70
    int nInitArg;               // 0x74
    char pad78[0xC];
    char pad84[0x14];
};


D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nType, int nGUID);   // 0x000000014032BC80
D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pParams);   // 0x00000001403AEEA0

inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline unsigned int UNITS_GetCastId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwOwnerGUID;
}

inline int MISSILE_GetSkill(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nSkillId;
}

inline int MISSILE_GetLevel(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nSkillLevel;
}

inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}
struct Record_1400C5F30
{
    char pad00[0x46];
    short nHitSubMissile[3];                // 0x46
};
Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30

// 0x00000001403A6680
int sub_00000001403A6680(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    const Record_1400C5F30* pRecord = sub_00000001400C5F30(pGame->nVersion, UNITS_GetClassId(pMissile));
    if (!pRecord || pRecord->nHitSubMissile[0] < 0)
        return 1;

    D2MissileStrc tParams = {};
    tParams.pOwner = SUNIT_GetOwner(pGame, pMissile);
    tParams.nSkill = MISSILE_GetSkill(pMissile);
    tParams.nSkillLevel = MISSILE_GetLevel(pMissile);
    tParams.castId = UNITS_GetCastId(pMissile);
    tParams.pOrigin = pMissile;
    tParams.nMissile = pRecord->nHitSubMissile[0];
    Create(pGame, &tParams);
    if (pRecord->nHitSubMissile[1] >= 0)
    {
        tParams.nMissile = pRecord->nHitSubMissile[1];
        Create(pGame, &tParams);
    }
    if (pRecord->nHitSubMissile[2] >= 0)
    {
        tParams.nMissile = pRecord->nHitSubMissile[2];
        Create(pGame, &tParams);
    }
    return 1;
}
