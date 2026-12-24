#include "D2Assert.h"

struct D2DynamicPathStrc
{
    unsigned short wOffsetX, wX, wOffsetY, wY;
    char pad08[8];
    unsigned short wTargetX, wTargetY;
    char pad14[0x34];
    unsigned dwFlags;
    char pad4C[0xC];
    int nMissilePattern;
    char pad5C[0x14];
    struct D2UnitStrc* pTargetUnit;
};
struct D2StaticPathStrc { char pad00[0x10]; int nX, nY; };
struct D2MissileDataStrc { char pad00[0xC]; short nSkill, nLevel; };
struct D2UnitStrc
{
    int dwUnitType, dwClassId;
    unsigned dwUnitId;
    int mode;
    D2MissileDataStrc* pMissileData;
    char pad18[0x20];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };
    char pad40[0xA8];
    int nOwnerType, nOwnerId;
    char padF0[0x38];
    unsigned secondaryFlags;
    int dwOwnerGUID;
};
struct D2GameStrc { char pad00[0x106]; unsigned char nVersion; };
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
    return pData->nLevel;
}

inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}

inline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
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

extern const int g_0000000141630820[8];   // 0x0000000141630820
extern const int g_0000000141630758[8];   // 0x0000000141630758

inline int UNITS_GetCastId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwOwnerGUID;
}

// Eight missiles around the origin, or every nStep-th of them.
__forceinline int MISSMODE_CreatePantherPotGreenSubmissiles(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pOrigin, int nMissile, int nSkill, int nLevel, int nStep, int nCastId)
{
    Record_1400C5F30* pMissilesTxtRecord = sub_00000001400C5F30(pGame->nVersion, nMissile);
    if (!pMissilesTxtRecord)
        return 0;

    D2MissileStrc tParams = {};
    tParams.dwFlags = 0x1F;
    tParams.pOwner = pOwner;
    tParams.pOrigin = pOrigin;
    tParams.nMissile = nMissile;
    tParams.nX = CLIENTS_GetUnitX(pOrigin);
    tParams.nY = CLIENTS_GetUnitY(pOrigin);
    tParams.castId = nCastId;
    tParams.nSkill = nSkill;
    tParams.nSkillLevel = nLevel;
    tParams.nLoops = nLevel - 1;
    tParams.nVelocity = pMissilesTxtRecord->dwParam[0] << 7;
    for (int i = 0; i < 8; i += nStep)
    {
        tParams.nTargetX = g_0000000141630820[i];
        tParams.nTargetY = g_0000000141630758[i];
        Create(pGame, &tParams);
    }
    return 1;
}

// 0x00000001403A3F80
int MISSMODE_SrvHit25_PantherPotGreen(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
    Record_1400C5F30* pMissilesTxtRecord = sub_00000001400C5F30(pGame->nVersion, MISSILE_GetClassId(pMissile));
    if (!pMissilesTxtRecord || pMissilesTxtRecord->nHitSubMissile[0] < 0)
        return 1;

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
        return 1;

    if (!pUnit)
        pUnit = pMissile;

    int nStep = pMissilesTxtRecord->dwHitPar[0];
    if (nStep < 1)
        nStep = 1;
    const short& nSubMissile = pMissilesTxtRecord->nHitSubMissile[0];
    MISSMODE_CreatePantherPotGreenSubmissiles(pGame, pOwner, pUnit, nSubMissile, MISSILE_GetSkill(pMissile), MISSILE_GetLevel(pMissile), nStep, UNITS_GetCastId(pMissile));
    return 3;
}
