// iblis: std:c++17
#include "D2Assert.h"

#include <math.h>

struct StatList;
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc
{
    unsigned short wOffsetX, wX, wOffsetY, wY;
    char pad08[8];
    unsigned short wTargetX, wTargetY;
    char pad14[0xC];
    D2ActiveRoomStrc* pRoom;
    char pad28[0x20];
    unsigned dwFlags;
    char pad4C[0xC];
    int nMissilePattern;
    char pad5C[0x14];
    struct D2UnitStrc* pTargetUnit;
};
struct D2StaticPathStrc { char pad00[0x10]; int nX, nY; };
struct D2MissileDataStrc
{
    char pad00[0xC];
    short nSkill, nSkillLevel;
    short nTotalFrames;
    char pad12[2];
    float flCurrentFrame;
    char pad18[0x18];
    int nTargetX, nTargetY;
};
struct D2SeedStrc { unsigned int nLowSeed, nHighSeed; };
struct D2UnitStrc
{
    int dwUnitType, dwClassId;
    unsigned dwUnitId;
    int mode;
    D2MissileDataStrc* pMissileData;
    char pad18[0x10];
    D2SeedStrc pSeed;
    char pad30[8];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };
    char pad40[0x48];
    StatList* pStatList;
    char pad90[0x58];
    int nOwnerType, nOwnerId;
    char padF0[0x34];
    unsigned dwFlagEx;
    unsigned secondaryFlags;
    int dwOwnerGUID;
    char pad130[0x28];
    D2UnitStrc* pListNext;
    char pad160[0x5D];
    unsigned char nVersion;
};
struct D2GameStrc
{
    char pad00[0x106];
    unsigned char nVersion;
    char pad107[0x69];
    int dwGameFrame;
    char pad174[0x20BC];
    D2UnitStrc* pPlayerList[128];
    D2UnitStrc* pMonsterList[128];
    D2UnitStrc* pObjectList[128];
    D2UnitStrc* pItemList[128];
    D2UnitStrc* pMissileList[128];
};
struct Record_1400C5F30
{
    char pad00[0x3A];
    short nSubMissile[3];
    char pad40[6];
    short nHitSubMissile[4];
    char pad4E[0xE];
    int dwParam[5];
    int dwHitPar[13];
    int dwSrvCalc;
    char padA8[0x14];
    int dwRangeCalc;
};

extern "C" float __cdecl ceilf(float _X);   // 0x0000000141518C38
Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nType, int nGUID);   // 0x000000014032BC80
int sub_0000000140399200(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140399200

inline unsigned int MISSILE_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}


inline int* MISSILE_GetTargetXPointer(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return nullptr;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return nullptr;
    return &pData->nTargetX;
}

inline int MISSILE_GetTargetX(D2UnitStrc* pUnit)
{
    int* pTargetX = MISSILE_GetTargetXPointer(pUnit);
    if (!pTargetX)
        return 0;
    return *pTargetX;
}

inline int MISSILE_GetCurrentFrame(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return (int)ceilf(pData->flCurrentFrame / 40.0f);
}

inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}

inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}


inline int UNITS_GetUnitType(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline int SUNIT_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 1;
    if (pUnit->dwFlagEx & 0x10000)
        return 1;
    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
        if (pUnit->mode == 0 || pUnit->mode == 17)
            return 1;
        return 0;
    case 1:
        if (pUnit->mode == 0 || pUnit->mode == 12)
            return 1;
        return 0;
    }
    if (pUnit->secondaryFlags & 0x4000000)
        return 1;
    return 0;
}

struct D2LevelRecordStrc { char pad00[0x1F8]; int nLevelId; };
struct D2DrlgRoomStrc { char pad00[0x90]; D2LevelRecordStrc* pLevel; };
struct D2ActiveRoomStrc { char pad00[0x18]; D2DrlgRoomStrc* pDrlgRoom; };

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
int sub_000000014032E420(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, bool bArg);   // 0x000000014032E420
void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x00000001402818C0
struct Path;
struct Unit;
void sub_0000000140224420(Path* pPath, Unit* pUnit, int nArg3, int nArg4);   // 0x0000000140224420

inline bool DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return false;
    switch (pRoom->pDrlgRoom->pLevel->nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    default:
        return false;
    }
}

inline D2UnitStrc* PATH_GetTargetUnit(D2DynamicPathStrc* pPath)
{
    if (!pPath)
        return nullptr;
    return pPath->pTargetUnit;
}

inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_000000014032D070(pGame, pUnit);
    D2UnitStrc* pTarget = PATH_GetTargetUnit(UNITS_GetDynamicPath(pUnit));
    if (pTarget == pUnit)
        return nullptr;
    return pTarget;
}

// 0x0000000140399F20
int MISSMODE_SrvDo07_GuidedArrow_BoneSpirit(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    Record_1400C5F30* pMissilesTxtRecord = sub_00000001400C5F30(pGame->nVersion, MISSILE_GetClassId(pMissile));
    if (!pMissilesTxtRecord)
        return 2;

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (SUNIT_IsDead(pOwner) || DUNGEON_IsRoomInTown(UNITS_GetRoom(pMissile)))
        return 2;

    if (MISSILE_GetTargetX(pMissile) & 1)
    {
        sub_000000014032D070(pGame, pMissile);
        D2DynamicPathStrc* pPath = UNITS_GetDynamicPath(pMissile);
        D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pMissile);
        if (pTarget && (SUNIT_IsDead(pTarget) || !sub_000000014032E420(pGame, pOwner, pTarget, true)))
            pTarget = nullptr;

        int nPeriod = pMissilesTxtRecord->dwParam[0];
        if (nPeriod <= 0)
            nPeriod = 5;

        if (pTarget && !(MISSILE_GetCurrentFrame(pMissile) % nPeriod))
        {
            const int nDistance = UNITS_GetDistanceToOtherUnit(pMissile, pTarget);
            if (nDistance > 3 && nDistance < 25)
                sub_0000000140224420(reinterpret_cast<Path*>(pPath), reinterpret_cast<Unit*>(pMissile), 0, 1);
        }
    }

    return sub_0000000140399200(pGame, pMissile);
}
