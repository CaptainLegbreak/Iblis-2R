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
    char _unk0x00[0x4E];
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
    int dwCalc1;                            // 0x190
    char _unk0x194[0x2EC - 0x194];
};

struct Unit;
struct Unit_14006EC60;
struct Object_1402019A0;

struct ClientMissileBarrage_140124850
{
    D2UnitStrc* pOwner;                     // 0x00
    D2UnitStrc* pOrigin;                    // 0x08
    int nSkillId;                           // 0x10
    int nSkillLevel;                        // 0x14
    int nMaxTargets;                        // 0x18
    int nMissileId;                         // 0x1C
    int nCastId;                            // 0x20
};

struct ClientAuraCallback_140124850;

Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90
Unit* sub_000000014006EC60(Unit_14006EC60* pUnit);   // 0x000000014006EC60
Record_1400DD730* sub_00000001400DD730(uint8_t nVersion, int nId);   // 0x00000001400DD730
int sub_00000001402C1610(unsigned char version, Object_1402019A0* unit, int offset, int id, int level);   // 0x00000001402C1610
int sub_0000000140124850(const ClientAuraCallback_140124850* pAuraCallback, D2UnitStrc* pTarget);   // 0x0000000140124850
void sub_00000001401B82C0(D2UnitStrc* pRoot, int nX, int nY, int nRange, int nFlags, int (*pfnVisit)(const ClientAuraCallback_140124850*, D2UnitStrc*), ClientMissileBarrage_140124850* pArgs, int nMode);   // 0x00000001401B82C0
// iblis: differs the walker hands the visitor this unit's argument block as its context, typed here for the call site

inline uint8_t UNITS_GetDataSet(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        return pUnit->nDataSet;
    }
    return 0;
}

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        return pUnit->dwClassId;
    }
    return -1;
}

inline Record_1400DD730* MISSILE_GetMissilesTxtRecordFromUnit(D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return sub_00000001400DD730(0, -1);
    }
    return sub_00000001400DD730(pUnit->nDataSet, pUnit->dwClassId);
}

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

// Client side of a missile's area scan: sends its sub-missile at up to the record's number of targets around it.
// 0x00000001401249A0
int sub_00000001401249A0(D2UnitStrc* pMissile, D2UnitStrc* pTarget)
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
    if (!pMissilesTxtRecord || pMissilesTxtRecord->nIndex < 0)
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

    D2UnitStrc* pOwner = reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(pMissile)));
    if (!pOwner)
    {
        return 1;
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
        nParam = sub_00000001402C1610(nVersion, reinterpret_cast<Object_1402019A0*>(pOwner), pSkillsTxtRecord->dwCalc1, nSkillId, nSkillLevel);
        if (nParam < 1)
        {
            nParam = 1;
        }
    }

    int nFlags = pSkillsTxtRecord->dwAuraFilter;
    if (!nFlags)
    {
        nFlags = 0xA783;
    }

    ClientMissileBarrage_140124850 tArg;
    tArg.pOwner = pOwner;
    tArg.pOrigin = pMissile;
    tArg.nCastId = pMissile->dwOwnerGUID;
    tArg.nSkillId = nSkillId;
    tArg.nSkillLevel = nSkillLevel;
    tArg.nMaxTargets = nParam;
    tArg.nMissileId = pMissilesTxtRecord->nIndex;
    sub_00000001401B82C0(pOwner, nX, nY, nRange, nFlags, sub_0000000140124850, &tArg, 1);

    return 1;
}
