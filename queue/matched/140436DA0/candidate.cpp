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

struct D2MissileDataStrc
{
    char unk0x00[0x30];
    int nTargetType;                        // 0x30
    int nTargetId;                          // 0x34
};
struct D2SkillsTxt
{
    char unk0x00[0x6E];
    short wSrvOverlay;                      // 0x6E
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char unk0x0C[0x4];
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
};

struct D2DataTablesStrc
{
    char unk0x00[0x1230];
    int nRecords_1268;                      // 0x1268
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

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
D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pMissileParams);   // 0x00000001403AEEA0
const D2SkillsTxt* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
// iblis: differs the same objects under the type names this unit uses
int sub_00000001403FDFD0(D2UnitStrc* pUnit, int nSkillId);   // 0x00000001403FDFD0
void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay);   // 0x000000014023A360
// iblis: differs the same objects under the type names this unit uses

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

inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_000000014032D070(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    D2UnitStrc* pTarget = pPath ? pPath->pTargetUnit : nullptr;
    return pTarget != pUnit ? pTarget : nullptr;
}

inline int* MISSILE_GetTargetType(D2UnitStrc* pMissile)
{
    if (pMissile->dwUnitType == 3)
    {
        if (!pMissile->pMissileData)
            return nullptr;
        return &pMissile->pMissileData->nTargetType;
    }
    return nullptr;
}

inline int* MISSILE_GetTargetGUID(D2UnitStrc* pMissile)
{
    if (pMissile->dwUnitType == 3)
    {
        if (!pMissile->pMissileData)
            return nullptr;
        return &pMissile->pMissileData->nTargetId;
    }
    return nullptr;
}

inline void MISSILE_SetTargetType(D2UnitStrc* pMissile, int nTargetType)
{
    if (int* pTargetType = MISSILE_GetTargetType(pMissile))
        *pTargetType = nTargetType;
}

inline void MISSILE_SetTargetGUID(D2UnitStrc* pMissile, int nTargetGUID)
{
    if (int* pTargetGUID = MISSILE_GetTargetGUID(pMissile))
        *pTargetGUID = nTargetGUID;
}

// Fist of the Heavens: drops the skill's missile on the target, tells it whom to follow and shows the skill's overlay.
// 0x0000000140436DA0
int SKILLS_SrvDo080_FistOfTheHeavens(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxtRecord)
        return 0;
    const int nMissileId = sub_00000001403FDFD0(pUnit, nSkillId);
    if (nMissileId <= 0)
        return 0;
    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
        return 0;
    D2MissileStrc tParams = {};
    tParams.dwFlags = 1;
    tParams.pOwner = pUnit;
    tParams.nX = UNITS_GetXPosition(pTarget);
    tParams.nY = UNITS_GetYPosition(pTarget);
    tParams.nSkill = nSkillId;
    tParams.nSkillLevel = nSkillLevel;
    tParams.nMissile = nMissileId;
    D2UnitStrc* pMissile = Create(pGame, &tParams);
    if (!pMissile)
        return 0;
    MISSILE_SetTargetType(pMissile, pTarget->dwUnitType);
    MISSILE_SetTargetGUID(pMissile, pTarget->id);
    if (pSkillsTxtRecord->wSrvOverlay >= 0 && pSkillsTxtRecord->wSrvOverlay < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nRecords_1268)
        UNITS_SetOverlay(pTarget, pSkillsTxtRecord->wSrvOverlay);
    return 1;
}
