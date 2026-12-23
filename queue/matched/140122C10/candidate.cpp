#include <cstring>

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
    char _unk0x04[0x10 - 0x04];
    D2MissileDataStrc* pMissileData;        // 0x10
    char _unk0x18[0x38 - 0x18];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char _unk0x40[0x12C - 0x40];
    int dwOwnerGUID;                        // 0x12C
    char _unk0x130[0x1BD - 0x130];
    unsigned char nDataSet;                 // 0x1BD
};

struct Record_1400DD730
{
    char _unk0x00[0x5C];
    int nInnerVelocity;                     // 0x5C
    int nOuterVelocity;                     // 0x60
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

extern const int g_ringX[16];   // 0x000000014171C7E0
extern const int g_ringY[16];   // 0x000000014171C400
Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
D2UnitStrc* sub_000000014006EC60(D2UnitStrc* pUnit);   // 0x000000014006EC60
// iblis: differs the same object, seen through the types this unit names
void* sub_00000001401316E0(D2MissileStrc* pMissile, int nValue);   // 0x00000001401316E0

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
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
            return pUnit->pDynamicPath->wPosX;
        }
        return 0;
    }
}

__forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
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
            return pUnit->pDynamicPath->wPosY;
        }
        return 0;
    }
}

inline unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return 0;
    }
    return pUnit->nDataSet;
}

inline int MISSILE_GetSkill(D2UnitStrc* pMissile)
{
    if (!pMissile || pMissile->dwUnitType != UNIT_MISSILE)
    {
        return 0;
    }
    if (!pMissile->pMissileData)
    {
        return 0;
    }
    return pMissile->pMissileData->nSkill;
}

inline int MISSILE_GetLevel(D2UnitStrc* pMissile)
{
    if (!pMissile || pMissile->dwUnitType != UNIT_MISSILE)
    {
        return 0;
    }
    if (!pMissile->pMissileData)
    {
        return 0;
    }
    return pMissile->pMissileData->nSkillLevel;
}

// Throws one or two rings of an effect missile from another missile, every nth of sixteen directions.
// After Iblis-Codex's MISSILE_AddMissileEffect.
// 0x0000000140122C10
void MISSILE_AddMissileEffect(D2UnitStrc* pMissile, int nMissile, int nOuterStep, int nInnerStep, int nLoops)
{
    Record_1400DD730* pMissilesTxtRecord = sub_00000001400DD730(UNITS_GetDataSet(pMissile), nMissile);
    if (!nMissile)
    {
        return;
    }

    D2MissileStrc tMissile;
    memset(&tMissile, 0, sizeof(tMissile));
    tMissile.dwFlags = 0x17;
    if (nLoops > 0)
    {
        tMissile.dwFlags = 0x1F;
        tMissile.nLoops = nLoops;
    }

    tMissile.pOwner = sub_000000014006EC60(pMissile);
    tMissile.pOrigin = pMissile;
    tMissile.nMissile = nMissile;
    tMissile.nX = UNITS_GetXPosition(pMissile);
    tMissile.nY = UNITS_GetYPosition(pMissile);
    tMissile.nSkill = MISSILE_GetSkill(pMissile);
    tMissile.nSkillLevel = MISSILE_GetLevel(pMissile);
    tMissile.castId = pMissile->dwOwnerGUID;
    tMissile.nVelocity = pMissilesTxtRecord->nInnerVelocity << 7;

    const int nStep = nInnerStep < 1 ? 1 : nInnerStep;
    for (int i = 0; i < 16; i += nStep)
    {
        tMissile.nTargetX = g_ringX[i];
        tMissile.nTargetY = g_ringY[i];
        sub_00000001401316E0(&tMissile, 0);
    }

    if (nOuterStep > 0)
    {
        tMissile.nVelocity = pMissilesTxtRecord->nOuterVelocity << 7;
        for (int i = 1; i < 16; i += nOuterStep)
        {
            tMissile.nTargetX = g_ringX[i];
            tMissile.nTargetY = g_ringY[i];
            sub_00000001401316E0(&tMissile, 0);
        }
    }
}
