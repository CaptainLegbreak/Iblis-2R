#include "D2Assert.h"
#include <cstring>

struct D2ActiveRoomStrc;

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
    char _unk0x00[0x34];
    unsigned char nTargetY;                 // 0x34
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    char _unk0x0C[0x10 - 0x0C];
    D2MissileDataStrc* pMissileData;        // 0x10
    char _unk0x18[0x38 - 0x18];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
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

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2UnitStrc* sub_00000001402DFB00(D2ActiveRoomStrc* pRoom, int nType, int nClassId);   // 0x00000001402DFB00
D2UnitStrc* sub_00000001401316E0(D2MissileStrc* pMissile, int nValue);   // 0x00000001401316E0
// iblis: differs the same object, seen through the types this unit names

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline int PATH_GetXPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->wPosX;
}

inline int PATH_GetYPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->wPosY;
}

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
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
            return PATH_GetXPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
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
            return PATH_GetYPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

inline D2UnitStrc* MISSILE_SubmitMissileRequest(D2UnitStrc* pUnit, int nMissile, int nX, int nY, int nSkill, int nSkillLevel)
{
    if (!pUnit)
    {
        return nullptr;
    }
    D2MissileStrc tMissile;
    memset(&tMissile, 0, sizeof(tMissile));
    tMissile.dwFlags = 1;
    tMissile.pOwner = pUnit;
    tMissile.nX = nX;
    tMissile.nY = nY;
    tMissile.nSkill = nSkill;
    tMissile.nSkillLevel = nSkillLevel;
    tMissile.castId = -1;
    tMissile.nMissile = nMissile;
    *reinterpret_cast<int*>(&tMissile._unk0x78[0]) = 0;
    return sub_00000001401316E0(&tMissile, 0);
}

inline unsigned char* MISSILE_GetTargetY(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE)
    {
        if (D2MissileDataStrc* pData = pMissile->pMissileData)
        {
            return &pData->nTargetY;
        }
    }
    return nullptr;
}

inline void MISSILE_SetTargetY(D2UnitStrc* pMissile, unsigned char nValue)
{
    if (unsigned char* pField = MISSILE_GetTargetY(pMissile))
    {
        *pField = nValue;
    }
}

// Creates the tower mist (missile 0x123) at object 0x173 near the unit, or 15 subtiles up-left of the unit when
// there is none, then requests missile 0x14C there and clears its target.
// After Iblis-Codex's VIEW_SpawnMissileAtObject173.
// 0x000000014010BDC0
void VIEW_SpawnMissileAtObject173(D2UnitStrc* pUnit)
{
    D2UnitStrc* pObject = sub_00000001402DFB00(UNITS_GetRoom(pUnit), 2, 0x173);
    int nX;
    int nY;
    if (pObject)
    {
        nX = UNITS_GetXPosition(pObject);
        nY = UNITS_GetYPosition(pObject);
    }
    else
    {
        nX = UNITS_GetXPosition(pUnit) - 15;
        nY = UNITS_GetYPosition(pUnit) - 15;
    }

    D2MissileStrc tMissileParams;
    memset(&tMissileParams, 0, sizeof(tMissileParams));
    tMissileParams.dwFlags = 0x420;
    tMissileParams.nMissile = 0x123;
    tMissileParams.pOwner = pUnit;
    tMissileParams.pOrigin = pUnit;
    tMissileParams.nTargetX = nX;
    tMissileParams.nTargetY = nY;
    tMissileParams.nSkillLevel = 1;
    tMissileParams.castId = -1;
    sub_00000001401316E0(&tMissileParams, 0);

    D2UnitStrc* pMissile = MISSILE_SubmitMissileRequest(pUnit, 0x14C, nX, nY, 0, 1);
    if (pMissile)
    {
        MISSILE_SetTargetY(pMissile, 0);
    }
}
