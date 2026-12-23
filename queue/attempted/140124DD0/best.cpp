#include "D2Assert.h"

// After Iblis-Codex's MISSILE_ScanAreaCreateMissiles (D2Client/UNIT/Missile.cpp).

typedef unsigned char uint8_t;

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
    char _unk0x00[0x0C];
    short nSkill;                           // 0x0C
    short nSkillLevel;                           // 0x0E
    char _unk0x10[0x30 - 0x10];
    int nTargetType;                        // 0x30
    int nTargetId;                          // 0x34
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x10 - 0x08];
    D2MissileDataStrc* pMissileData;        // 0x10
    char _unk0x18[0x38 - 0x18];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char _unk0x40[0x12C - 0x40];
    int dwOwnerGUID;                             // 0x12C
    char _unk0x130[0x1BD - 0x130];
    unsigned char nDataSet;                 // 0x1BD
};

struct Record_1400DD730
{
    char _unk0x00[0x46];
    short wHitSubMissile;                   // 0x46
    char _unk0x48[0x4E - 0x48];
    short nIndex;                // 0x4E
    char _unk0x50[0x90 - 0x50];
    int dwCltHitPar[2];                     // 0x90
    char _unk0x98[0x1CC - 0x98];
};

struct Record_1401B7560
{
    char _unk0x00[0x70];
    int dwAuraFilter;                       // 0x70
    char _unk0x74[0x84 - 0x74];
    int auraRange;                    // 0x84
    char _unk0x88[0x190 - 0x88];
    char _unk0x190[0x19C - 0x190];
    int dwCalc3;                            // 0x19C
    char _unk0x1A0[0x2EC - 0x1A0];
};

struct Unit;
struct Unit_14006EC60;
struct Object_1402019A0;

struct ClientHitScan_140124C20
{
    D2UnitStrc* pOwner;                     // 0x00
    D2UnitStrc* pOrigin;                    // 0x08
    D2UnitStrc* pTarget;                    // 0x10
    int nSkillId;                           // 0x18
    int nSkillLevel;                        // 0x1C
    int nParam;                             // 0x20
    int nMissileId;                         // 0x24
    int nCastId;                            // 0x28
};

struct ClientHitScanCallback_140124C20;

Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90
Unit* sub_000000014006EC60(Unit_14006EC60* pUnit);   // 0x000000014006EC60
D2UnitStrc* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
Record_1400DD730* sub_00000001400DD730(uint8_t nVersion, int nId);   // 0x00000001400DD730
int sub_00000001402C1610(unsigned char version, Object_1402019A0* unit, int offset, int id, int level);   // 0x00000001402C1610
int sub_0000000140124C20(const ClientHitScanCallback_140124C20* pCallback, D2UnitStrc* pTarget);   // 0x0000000140124C20
void sub_00000001401B82C0(D2UnitStrc* pRoot, int nX, int nY, int nRange, int nFlags, int (*pfnVisit)(const ClientHitScanCallback_140124C20*, D2UnitStrc*), ClientHitScan_140124C20* pArgs, int nMode);   // 0x00000001401B82C0
// iblis: differs the walker hands the visitor this unit's argument block as its context, typed here for the call site

inline int MISSILE_GetSkill(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != UNIT_MISSILE)
        return 0;
    D2MissileDataStrc* p = pUnit->pMissileData;
    if (!p)
        return 0;
    return p->nSkill;
}

inline int MISSILE_GetLevel(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != UNIT_MISSILE)
        return 0;
    D2MissileDataStrc* p = pUnit->pMissileData;
    if (!p)
        return 0;
    return p->nSkillLevel;
}

inline D2MissileDataStrc* MISSILE_GetDataTargetType(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != UNIT_MISSILE)
        return nullptr;
    return pUnit->pMissileData;
}
inline int* MISSILE_GetTargetTypePtr(D2UnitStrc* pUnit)
{
    D2MissileDataStrc* p = MISSILE_GetDataTargetType(pUnit);
    if (!p)
        return nullptr;
    return &p->nTargetType;
}

inline D2MissileDataStrc* MISSILE_GetDataTargetId(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != UNIT_MISSILE)
        return nullptr;
    return pUnit->pMissileData;
}
inline int* MISSILE_GetTargetIdPtr(D2UnitStrc* pUnit)
{
    D2MissileDataStrc* p = MISSILE_GetDataTargetId(pUnit);
    if (!p)
        return nullptr;
    return &p->nTargetId;
}

inline int MISSILE_GetTargetType(D2UnitStrc* pUnit)
{
    int* p = MISSILE_GetTargetTypePtr(pUnit);
    return p ? *p : 6;
}

inline int MISSILE_GetTargetId(D2UnitStrc* pUnit)
{
    int* p = MISSILE_GetTargetIdPtr(pUnit);
    return p ? *p : 0;
}

static __forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

static __forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

// Client side of a missile's hit scan: finds the missile's target, then hands the units around it to the hit callback.
// After Iblis-Codex's MISSILE_CltHitScanArea (D2Client/UNIT/Missile.cpp).
// 0x0000000140124DD0
int sub_0000000140124DD0(D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
    unsigned char nVersion;
    unsigned nClassId;
    if (!pMissile)
    {
        nVersion = 0;
        nClassId = ~0u;
    }
    else
    {
        nVersion = pMissile->nDataSet;
        nClassId = pMissile->dwClassId;
    }
    Record_1400DD730* pMissilesTxtRecord = sub_00000001400DD730(nVersion, static_cast<int>(nClassId));
    if (!pMissilesTxtRecord || pMissilesTxtRecord->wHitSubMissile < 0)
    {
        return 1;
    }

    D2UnitStrc* pOwner = reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(pMissile)));
    if (!pOwner)
    {
        return 1;
    }

    const int nSkillId = MISSILE_GetSkill(pMissile);
    const int nSkillLevel = MISSILE_GetLevel(pMissile);
    Record_1401B7560* pSkillsTxtRecord = sub_000000014006CD90(nVersion, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 1;
    }

    int nTargetType = 6;
    if (int* pTargetType = MISSILE_GetTargetTypePtr(pMissile))
    {
        nTargetType = *pTargetType;
    }
    D2UnitStrc* pTarget = sub_000000014006DD30(MISSILE_GetTargetId(pMissile), nTargetType);
    if (!pTarget)
    {
        return 0;
    }

    const int nX = UNITS_GetXPosition(pMissile);
    const int nY = UNITS_GetYPosition(pMissile);

    int nRange = pMissilesTxtRecord->dwCltHitPar[0];
    if (nRange <= 0)
    {
        nRange = sub_00000001402C1610(nVersion, reinterpret_cast<Object_1402019A0*>(pOwner), pSkillsTxtRecord->auraRange, nSkillId, nSkillLevel);
        if (nRange < 1)
        {
            nRange = 1;
        }
    }

    int nParam = pMissilesTxtRecord->dwCltHitPar[1];
    if (nParam <= 0)
    {
        nParam = sub_00000001402C1610(nVersion, reinterpret_cast<Object_1402019A0*>(pOwner), pSkillsTxtRecord->dwCalc3, nSkillId, nSkillLevel);
        if (nParam < 1)
        {
            nParam = 1;
        }
    }

    int nFlags = pSkillsTxtRecord->dwAuraFilter;
    if (nFlags)
    {
        nFlags = 0xA683;
    }

    ClientHitScan_140124C20 tArg;
    tArg.pOwner = pOwner;
    tArg.pOrigin = pMissile;
    tArg.pTarget = pTarget;
    tArg.nCastId = pMissile->dwOwnerGUID;
    tArg.nSkillId = nSkillId;
    tArg.nSkillLevel = nSkillLevel;
    tArg.nParam = nParam;
    tArg.nMissileId = pMissilesTxtRecord->nIndex;
    sub_00000001401B82C0(pOwner, nX, nY, nRange, nFlags, sub_0000000140124C20, &tArg, 0);

    return 1;
}
