#include "D2Assert.h"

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
    float fMilliseconds;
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
    char pad130[0x8D];
    unsigned char nVersion;
};
struct D2GameStrc { char pad00[0x106]; unsigned char nVersion; char pad107[0x69]; int dwGameFrame; };
struct Record_1400C5F30
{
    char pad00[0x3A];
    short nSubMissile[3];
    char pad40[6];
    short nHitSubMissile[4];
    char pad4E[0xE];
    int dwParam[5];
    int dwHitPar[3];
};
struct D2MissileStrc
{
    unsigned dwFlags;
    D2UnitStrc* pOwner;
    D2UnitStrc* pOrigin;
    D2UnitStrc* pTarget;
    int nMissile;
    int nX, nY;
    int nTargetX, nTargetY;
    int nGFXArg;
    int nVelocity;
    int nSkill, nSkillLevel;
    int nLoops;
    char pad48[0x20];
    int castId;
    char pad6C[0x2C];
};

Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nType, int nGUID);   // 0x000000014032BC80
int sub_0000000140399200(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140399200
void sub_00000001403AC520(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget, int bExpire);   // 0x00000001403AC520
D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pParams);   // 0x00000001403AEEA0

inline unsigned MISSILE_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0xFFFFFFFF;
    return pUnit->dwClassId;
}

inline int MISSILE_GetSkill(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nSkill;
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

inline int UNITS_GetUnitType(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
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

// The unit type through its getter: the original tests it again after a null target x pointer.
inline int* MISSILE_GetTargetYPointer(D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitType(pUnit) != 3)
        return nullptr;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return nullptr;
    return &pData->nTargetY;
}

inline int MISSILE_GetTargetX(D2UnitStrc* pUnit)
{
    int* pTargetX = MISSILE_GetTargetXPointer(pUnit);
    if (!pTargetX)
        return 0;
    return *pTargetX;
}

inline int MISSILE_GetTargetY(D2UnitStrc* pUnit)
{
    int* pTargetY = MISSILE_GetTargetYPointer(pUnit);
    if (pTargetY)
        return *pTargetY;
    return 0;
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

inline int PATH_HasEnteredNewSubtile(D2DynamicPathStrc* pPath)
{
    if (!pPath)
        return 0;
    return pPath->dwFlags & 8;
}

// 0x000000014039E920
int MISSMODE_SrvDo31_WakeOfDestructionMaker_BaalColdMaker(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    Record_1400C5F30* pMissilesTxtRecord = sub_00000001400C5F30(pGame->nVersion, MISSILE_GetClassId(pMissile));
    if (!pMissilesTxtRecord || pMissilesTxtRecord->nSubMissile[0] < 0)
        return 2;

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
    {
        sub_00000001403AC520(pGame, pMissile, nullptr, 0);
        return 2;
    }

    if (PATH_HasEnteredNewSubtile(UNITS_GetDynamicPath(pMissile)))
    {
        const int nX = MISSILE_GetTargetX(pMissile);
        const int nY = MISSILE_GetTargetY(pMissile);
        D2MissileStrc tParams = {};
        tParams.dwFlags = 2;
        tParams.pOwner = pOwner;
        tParams.pOrigin = pMissile;
        tParams.nSkill = MISSILE_GetSkill(pMissile);
        tParams.nSkillLevel = MISSILE_GetLevel(pMissile);
        tParams.castId = pMissile->dwOwnerGUID;
        tParams.nMissile = pMissilesTxtRecord->nSubMissile[0];
        tParams.nTargetX = nX;
        tParams.nTargetY = nY;
        Create(pGame, &tParams);
        tParams.nTargetX = -nX;
        tParams.nTargetY = -nY;
        Create(pGame, &tParams);
    }

    return sub_0000000140399200(pGame, pMissile);
}
