#include "D2Assert.h"

#pragma pack(push, 1)
struct D2DynamicPathStrc
{
    union
    {
        struct
        {
            unsigned short wOffsetX, wPosX, wOffsetY, wPosY;
        };
        struct
        {
            int dwPrecisionX;                          // +0x00
            int dwPrecisionY;                          // +0x04
        };
    };
    unsigned char pad0008[0x96 - 0x08];
    int nDirectionX;                                   // +0x96
    int nDirectionY;                                   // +0x9A
};
#pragma pack(pop)

enum D2C_UnitTypes
{
    UNIT_PLAYER = 0,
    UNIT_MONSTER = 1,
    UNIT_OBJECT = 2,
    UNIT_MISSILE = 3,
    UNIT_ITEM = 4,
    UNIT_TILE = 5,
};

struct D2CoordStrc
{
    unsigned int nX;
    unsigned int nY;
};

struct D2StaticPathStrc
{
    void* pRoom;                                       // +0x00
    int nTargetX;                                      // +0x08
    int nTargetY;                                      // +0x0C
    D2CoordStrc tGameCoords;                           // +0x10
};

struct D2UnitStrc
{
    int dwUnitType;                                    // +0x00
    unsigned char pad0004[0x38 - 0x04];
    union
    {
        D2DynamicPathStrc* pDynamicPath;               // +0x38
        D2StaticPathStrc* pStaticPath;                 // +0x38
    };
};

int sub_00000001402837E0(D2UnitStrc* pUnit);   // 0x00000001402837E0
// iblis: differs this unit's own view of the unit; same registers and sizes

inline unsigned int PATH_GetXPosition(D2DynamicPathStrc* hPath) {return hPath->wPosX;}
inline unsigned int PATH_GetYPosition(D2DynamicPathStrc* hPath) {return hPath->wPosY;}

static __forceinline unsigned int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetXPosition(pUnit->pDynamicPath);
        return 0;
    }
}

static __forceinline unsigned int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetYPosition(pUnit->pDynamicPath);
        return 0;
    }
}

static __forceinline void UNITS_GetPreciseCoords(D2UnitStrc* pUnit, float* pX, float* pY)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        *pX = (float)UNITS_GetXPosition(pUnit);
        *pY = (float)UNITS_GetYPosition(pUnit);
        break;
    default:
        if (pUnit->pDynamicPath)
        {
            const float fX = (float)pUnit->pDynamicPath->dwPrecisionX;
            const float fY = (float)pUnit->pDynamicPath->dwPrecisionY;
            *pX = fX * 1.52587890625e-05f;
            *pY = fY * 1.52587890625e-05f;
        }
        break;
    }
}

// Whether a moving target is heading away from the player: the target's direction against the line from the player
// to the target. A unit that is not a player answers whether it is moving itself.
// 0x00000001402838E0
int sub_00000001402838E0(D2UnitStrc* pPlayer, D2UnitStrc* pTarget)
{
    int bResult = 0;
    if (pPlayer && pPlayer->dwUnitType == UNIT_PLAYER)
    {
        if (sub_00000001402837E0(pTarget))
        {
            float fPlayerX, fPlayerY, fTargetX, fTargetY;
            UNITS_GetPreciseCoords(pPlayer, &fPlayerX, &fPlayerY);
            UNITS_GetPreciseCoords(pTarget, &fTargetX, &fTargetY);
            const float fDeltaX = fTargetX - fPlayerX;
            const float fDeltaY = fTargetY - fPlayerY;
            D2_ASSERT(pTarget->dwUnitType != UNIT_TILE);
            D2DynamicPathStrc* pPath = pTarget->pDynamicPath;
            bResult = 0.0f > (float)pPath->nDirectionY * fDeltaY + (float)pPath->nDirectionX * fDeltaX;
        }
    }
    else
    {
        bResult = sub_00000001402837E0(pPlayer) != 0;
    }
    return bResult;
}
