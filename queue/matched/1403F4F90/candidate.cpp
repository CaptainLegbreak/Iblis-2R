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
    char pad130[0x8D];
    unsigned char nVersion;
};
struct D2GameStrc { char pad00[0x106]; unsigned char nVersion; char pad107[0x69]; int dwGameFrame; };
struct Record_1400DD730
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

Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nType, int nGUID);   // 0x00000001403772D0
int sub_00000001403F17D0(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x00000001403F17D0
D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pParams);   // 0x0000000140407790

inline unsigned MISSILE_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0xFFFFFFFF;
    return pUnit->dwClassId;
}

inline D2MissileDataStrc* MISSILE_GetData(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return nullptr;
    return pUnit->pMissileData;
}

inline int MISSILE_GetSkill(D2UnitStrc* pUnit)
{
    if (!MISSILE_GetData(pUnit))
        return 0;
    return MISSILE_GetData(pUnit)->nSkill;
}

inline int MISSILE_GetLevel(D2UnitStrc* pUnit)
{
    if (!MISSILE_GetData(pUnit))
        return 0;
    return MISSILE_GetData(pUnit)->nSkillLevel;
}

inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_00000001403772D0(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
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

inline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wX;
        return 0;
    }
}

inline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wY;
        return 0;
    }
}

// 0x00000001403F4F90
int MISSMODE_SrvDo23_24_SuccFireBall_FirestormMaker(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    Record_1400DD730* pMissilesTxtRecord = sub_00000001400DD730(pGame->nVersion, MISSILE_GetClassId(pMissile));
    if (!pMissilesTxtRecord || pMissilesTxtRecord->nSubMissile[0] == 0)
        return 2;

    if (PATH_HasEnteredNewSubtile(UNITS_GetDynamicPath(pMissile)))
    {
        D2MissileStrc tParams = {};
        tParams.dwFlags = 1;
        if (pMissilesTxtRecord->dwParam[0] > 0)
        {
            tParams.dwFlags = 9;
            tParams.nLoops = pMissilesTxtRecord->dwParam[0];
        }
        tParams.pOwner = SUNIT_GetOwner(pGame, pMissile);
        tParams.nX = CLIENTS_GetUnitX(pMissile);
        tParams.nY = CLIENTS_GetUnitY(pMissile);
        tParams.nSkill = MISSILE_GetSkill(pMissile);
        tParams.nSkillLevel = MISSILE_GetLevel(pMissile);
        tParams.castId = pMissile->dwOwnerGUID;
        tParams.nMissile = pMissilesTxtRecord->nSubMissile[0];
        Create(pGame, &tParams);
    }

    return sub_00000001403F17D0(pGame, pMissile);
}
